/* Mine-shot targeting, construction, trace, and vehicle-event helpers.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

extern int D_2412AC;
extern int D_24145C;
extern float D_246E60;
extern int D_246E78;
extern int D_246E80[];
extern float D_25BA20[4];
extern float D_25BA40[4];
extern void *g_vaPlayerStructArray_Metropolis[8];
extern Moby *vaBEGIN_MOBY_PTR_Metropolis;
extern unsigned char g_mineShotPlayerIndexTable_Metropolis[];

extern Moby *vaMobyCreateFunc_Metropolis(int oClass, int pvarSize);
extern void *vaGuberGetObjectByMoby_Metropolis(Moby *moby);
extern int mobyIsDynamicClassTag9_Metropolis(Moby *moby);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(Moby *moby);
extern float randomFloatRange_Metropolis(float minimum, float maximum);
extern int randomIntMod_Metropolis(int modulus);
extern void playerBuildMovementSpaceVector_Metropolis(
    float x, float y, float z, void *player, float *out, int movementSpace);
extern int vaCollLineFix_Metropolis(
    const float *start, const float *end, int flags, Moby *ignore,
    int finalArgument);
extern void vecScale_Metropolis(float scale, float *out, const float *in);
extern int playerResolveRelativeLineTrace_Metropolis(
    float tolerance, void *player, const float *targetPosition,
    void *minePvars, const float *traceStart, float *velocity,
    Moby *playerMoby, int enabled, int zero, float *traceOutput,
    int stackZero);
extern void queueDeferredCallback_Metropolis(
    void (*callback)(Moby *), Moby *moby);
extern void mineShotDrawDeferredTraceEffect_Metropolis(Moby *moby);
extern Moby *mineShotFindByPlayerAndShortId_Metropolis(
    int playerIndex, int shortId);
extern void *vaGuberGetObjectByUID_Metropolis(int uid);
extern float vecDistance_Metropolis(const float *first, const float *second);
extern float vecDistanceSquared_Metropolis(
    const float *first, const float *second);
extern int vaSoundMobyPlayFunc_Metropolis(int sound, int flags, Moby *moby);
extern void playerRememberMineShotShortId_Metropolis(
    void *player, short shortId);

#define MS_U8(base, offset) \
    (*(unsigned char *)((unsigned char *)(base) + (offset)))
#define MS_S16(base, offset) \
    (*(short *)((unsigned char *)(base) + (offset)))
#define MS_U16(base, offset) \
    (*(unsigned short *)((unsigned char *)(base) + (offset)))
#define MS_I32(base, offset) \
    (*(int *)((unsigned char *)(base) + (offset)))
#define MS_U32(base, offset) \
    (*(unsigned int *)((unsigned char *)(base) + (offset)))
#define MS_F32(base, offset) \
    (*(float *)((unsigned char *)(base) + (offset)))
#define MS_PTR(base, offset) \
    (*(void **)((unsigned char *)(base) + (offset)))

static void mineShotCopyVector(float *destination, const float *source)
{
    destination[0] = source[0];
    destination[1] = source[1];
    destination[2] = source[2];
    destination[3] = source[3];
}

static int mineShotProbeTargetMode(void *object, int mode)
{
    unsigned char *vtable = (unsigned char *)MS_PTR(object, 0x14);
    int (*probe)(void *, int) =
        *(int (**)(void *, int))(vtable + 0x1C);

    return probe(object, mode);
}

/* mineShotCanTargetMoby_Metropolis  76 instructions
 * contract : accept a target only when its team mode and class-specific probe allow it
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : supplied/resolved object vtables and their large +0x1a14 flag are trusted
 *
 * A target without a guber falls back to raw moby byte +0xbe: mode zero tests bit
 * 0x08 and mode one tests 0x10. Other modes fail. Guber-backed targets first reject
 * a zero low-nibble/inactive object and any nonzero mode probe. Dynamic class-tag-nine
 * mobies are then rejected; four exceptional oClasses additionally require probe(-1)
 * to return zero, while every other non-dynamic class is accepted.
 */
int mineShotCanTargetMoby_Metropolis(
    int mode, Moby *targetMoby, void *targetGuber)
{
    unsigned char objectFlags;
    short oClass;

    if (targetMoby == 0)
        return 0;
    if (targetGuber == 0) {
        targetGuber = vaGuberGetObjectByMoby_Metropolis(targetMoby);
        if (targetGuber == 0) {
            unsigned char triggers = MS_U8(targetMoby, 0xBE);

            if (mode == 0 && (triggers & 0x08u) != 0)
                return 1;
            if (mode != 1)
                return 0;
            return (triggers & 0x10u) != 0;
        }
    }

    objectFlags = MS_U8(targetGuber, 3);
    if ((objectFlags & 0x0Fu) == 0 && MS_U8(targetGuber, 0x1A14) == 0)
        return 0;
    if (mineShotProbeTargetMode(targetGuber, mode) != 0)
        return 0;
    if (mobyIsDynamicClassTag9_Metropolis(targetMoby))
        return 0;

    oClass = targetMoby->oClass;
    if (oClass == 0x107C || oClass == 0x107E ||
        oClass == 0x10C2 || oClass == 0x109D)
        return mineShotProbeTargetMode(targetGuber, -1) == 0;
    return 1;
}

/* mineShotTryTraceToPlayer_Metropolis  88 instructions
 * contract : trace a live mine from its owner movement-space point to a target
 * confidence: high
 * matchable: NO -- fallback trace has one float plus ten integer ABI lanes
 * risks    : valid owner/player pointers and collision output storage are trusted
 *
 * Owner index +0x7c is unsigned. A nonzero mine state suppresses future trace draw
 * through pvar halfword +0x36. Active owners build the point with three independent
 * float lanes (0,0,0.37). A direct collision replaces velocity with constant +Z/1024
 * and resets trace start; otherwise the full relative-trace ABI is used. Any successful
 * path queues the deferred local-owner draw callback.
 */
int mineShotTryTraceToPlayer_Metropolis(
    void *minePvars, Moby *mineMoby, const float *targetPosition)
{
    void *player = 0;
    unsigned int ownerIndex = MS_U16(minePvars, 0x7C);
    int traced = 0;

    if (ownerIndex < 8u)
        player = g_vaPlayerStructArray_Metropolis[ownerIndex];
    if (player == 0)
        return 0;
    if (MS_U8(mineMoby, 0x20) != 0) {
        MS_S16(minePvars, 0x36) = 1;
        return 0;
    }

    if (MS_U8(player, 0x1A14) != 0) {
        float movementPoint[4];

        playerBuildMovementSpaceVector_Metropolis(
            0.0f, 0.0f, 0.37f, player, movementPoint, 1);
        traced = vaCollLineFix_Metropolis(
            movementPoint, targetPosition, 50, mineMoby, 0);
        if (traced != 0) {
            vecScale_Metropolis(
                0.0009765625f, (float *)minePvars + 8, D_25BA40);
            mineShotCopyVector((float *)minePvars + 4, D_25BA20);
            traced = 1;
        } else {
            traced = playerResolveRelativeLineTrace_Metropolis(
                0.0032777779f, player, targetPosition, minePvars,
                (float *)minePvars + 4, (float *)minePvars + 8,
                (Moby *)MS_PTR(player, 0xB8), 1, 0,
                (float *)minePvars + 30, 0);
        }
    }
    if (traced != 0)
        queueDeferredCallback_Metropolis(
            mineShotDrawDeferredTraceEffect_Metropolis, mineMoby);
    return traced;
}

/* mineShotCreateFromVehicleWeapon_Metropolis  99 instructions
 * contract : allocate and initialize a mine fired by the vehicle weapon path
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : owner-state offsets, optional vector, class scale, and event id are trusted
 *
 * ## GHIDRA OMITTED A2, A3, T0, AND T1 FROM THE DECLARED SIGNATURE
 * The real ABI is parent, owner state, position, optional pvar vector, presence flag,
 * event id. Presence replaces the half-scale with class scale times D_246e60, copies
 * pvar +0, sets byte +0x51, and records the event id at +0x74.
 */
Moby *mineShotCreateFromVehicleWeapon_Metropolis(
    Moby *parent, void *ownerState, const float *position,
    const float *initialPvarVector, int hasInitialVector, int eventId)
{
    Moby *moby = vaMobyCreateFunc_Metropolis(0x1099, 0x80);
    unsigned char *pvars;

    if (moby == 0)
        return 0;
    pvars = (unsigned char *)moby->pVar;
    moby->updateDist = (char)0xFF;
    moby->drawDist = 0x7F;
    moby->pParent = parent;
    moby->scale *= 0.5f;
    moby->drawn = 1;
    moby->state = 0;
    MS_S16(pvars, 0x36) = 0;

    if (hasInitialVector != 0) {
        moby->scale = MS_F32(moby->pClass, 0x24) * D_246E60;
        mineShotCopyVector((float *)(pvars + 0x00), initialPvarVector);
        MS_U8(pvars, 0x51) = 1;
        MS_I32(pvars, 0x74) = eventId;
    }

    MS_U16(pvars, 0x7C) = MS_U16(ownerState, 0x2544);
    moby->guberMoby = MS_PTR(ownerState, 0x00);
    MS_I32(moby, 0x78) = 0;
    moby->modeBits |= 0x10u;
    mineShotCopyVector(moby->position, position);
    MS_F32(pvars, 0x38) = randomFloatRange_Metropolis(
        0.017453294f, 0.052359883f);
    MS_F32(pvars, 0x3C) = randomFloatRange_Metropolis(
        0.017453294f, 0.052359883f);
    MS_I32(pvars, 0x68) = -1;
    MS_I32(pvars, 0x6C) = 0;
    MS_I32(pvars, 0x5C) = D_2412AC;
    MS_I32(pvars, 0x64) = 0;
    MS_I32(pvars, 0x60) = 0;
    MS_I32(pvars, 0x70) = 0;
    MS_PTR(moby, 0x98) = 0;
    mobyRefreshTransformBoundsAndGrid_Metropolis(moby);
    return moby;
}

/* mineShotCreateFromWeapon_Metropolis  210 instructions
 * contract : initialize a normal mine and evict one nearby live mine above the cap
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : owner state, player mine tables, signed slot ids, and every candidate pvar
 *            are trusted; the retail owner-null path dereferences address +0x1a14
 *
 * Mode 0x30 forces collision flags to 0x20. Owner flags may add mode bits 0x41.
 * An active owner scans all eight signed mine lists, counting only distinct live state-
 * mask-six candidates within squared distance 900. random(10) chooses among the first
 * ten; when at least eleven qualify, that choice gets pvar +0x5c=-2 and update distance
 * 0xff. The count is reread from each table during iteration.
 */
Moby *mineShotCreateFromWeapon_Metropolis(
    Moby *parent, void *ownerState, const float *spawnPosition)
{
    Moby *moby = vaMobyCreateFunc_Metropolis(0x1099, 0x80);
    unsigned char *pvars;

    if (moby == 0)
        return 0;
    pvars = (unsigned char *)moby->pVar;
    if (D_24145C == 0x30)
        D_246E78 = 0x20;

    moby->drawn = 1;
    moby->drawDist = 0x40;
    moby->updateDist = (char)0xFF;
    moby->pParent = parent;
    moby->scale *= 0.5f;
    moby->state = 0;
    MS_S16(pvars, 0x36) = 0;
    ((unsigned long long *)pvars)[0] = 0;
    ((unsigned long long *)pvars)[1] = 0;
    MS_I32(pvars, 0x74) = 0;
    MS_U8(pvars, 0x51) = 0;
    MS_U16(pvars, 0x7C) = MS_U16(ownerState, 0x2544);
    moby->guberMoby = MS_PTR(ownerState, 0x00);
    MS_I32(moby, 0x78) = D_246E80[MS_I32(ownerState, 0x2548)];
    moby->modeBits |= 0x10u;
    mineShotCopyVector(moby->position, spawnPosition);
    MS_F32(pvars, 0x38) = randomFloatRange_Metropolis(
        0.017453294f, 0.052359883f);
    MS_F32(pvars, 0x3C) = randomFloatRange_Metropolis(
        0.017453294f, 0.052359883f);
    MS_I32(pvars, 0x68) = -1;
    MS_I32(pvars, 0x6C) = 0;
    MS_I32(pvars, 0x5C) = D_2412AC;
    MS_I32(pvars, 0x64) = 0;
    MS_I32(pvars, 0x60) = 0;
    MS_I32(pvars, 0x70) = 0;
    MS_PTR(moby, 0x98) = 0;

    if (ownerState != 0) {
        unsigned long long ownerFlags =
            *(unsigned long long *)((unsigned char *)ownerState + 0x1A08);

        if ((ownerFlags & 0xFFFF0000ULL) != 0 ||
            MS_I32(ownerState, 0x1310) == 2 ||
            MS_S16(ownerState, 0x2488) != 0)
            moby->modeBits |= 0x41u;
    }

    if (MS_U8(ownerState, 0x1A14) != 0) {
        int randomPick = randomIntMod_Metropolis(10);
        int nearbyCount = 0;
        Moby *selected = 0;
        int playerIndex;

        for (playerIndex = 0; playerIndex < 8; ++playerIndex) {
            unsigned char *table =
                g_mineShotPlayerIndexTable_Metropolis + playerIndex * 0x80;
            int listIndex;

            for (listIndex = 1;
                 listIndex <= MS_S16(table, 0x00);
                 ++listIndex) {
                int slot = MS_S16(table, listIndex * 2);
                Moby *candidate = (Moby *)((unsigned char *)
                    vaBEGIN_MOBY_PTR_Metropolis + slot * 0x100);

                if (candidate == 0 || MS_U8(candidate, 0x20) == 0xFEu ||
                    MS_U8(candidate, 0x20) == 0xFDu ||
                    MS_U8(candidate, 0xBC) != 0 ||
                    MS_I32(candidate->pVar, 0x5C) == -1 ||
                    candidate == moby ||
                    (MS_U8(candidate, 0x20) & 0x16u) != 6u)
                    continue;
                if (vecDistanceSquared_Metropolis(
                        candidate->position, moby->position) < 900.0f) {
                    if (nearbyCount == randomPick)
                        selected = candidate;
                    ++nearbyCount;
                }
            }
        }
        if (nearbyCount >= 11 && selected != 0) {
            MS_I32(selected->pVar, 0x5C) = -2;
            selected->updateDist = (char)0xFF;
        }
    }

    mobyRefreshTransformBoundsAndGrid_Metropolis(moby);
    return moby;
}

/* mineShotHandleVehicleWeaponEvent0d_Metropolis  144 instructions
 * contract : apply network cleanup, target, and position events to a vehicle mine
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : packed player index and UID object/vtable are unchecked; distance NaNs
 *            intentionally pass the target event's ordered greater-than rejection
 *
 * Packet +0x18 packs player in the high half and short id in the low. Missing mines
 * remember type-0x40 ids. Type 0x10 cleans up, 0x20 accepts only non-newer ticks and
 * a live target no farther than 20, and 0x40 marks a position mismatch when squared
 * distance exceeds the retail threshold 15 (not 225).
 */
void mineShotHandleVehicleWeaponEvent0d_Metropolis(void *packet)
{
    unsigned int packed = MS_U32(packet, 0x18);
    unsigned int playerIndex = packed >> 16;
    unsigned int shortId = packed & 0xFFFFu;
    unsigned int eventType = MS_U32(packet, 0x10);
    Moby *mine = mineShotFindByPlayerAndShortId_Metropolis(
        (int)playerIndex, (int)shortId);

    if (mine == 0) {
        if (eventType == 0x40u &&
            g_vaPlayerStructArray_Metropolis[playerIndex] != 0)
            playerRememberMineShotShortId_Metropolis(
                g_vaPlayerStructArray_Metropolis[playerIndex], (short)shortId);
        return;
    }

    {
        unsigned char *pvars = (unsigned char *)mine->pVar;

        if (eventType == 0x20u) {
            int packetTick = MS_I32(packet, 0x0C);
            int currentTick = MS_I32(pvars, 0x30);

            if (currentTick == 0 || packetTick <= currentTick) {
                void *object;
                unsigned char *vtable;
                Moby *(*getMoby)(void *);
                Moby *target;

                MS_I32(pvars, 0x30) = packetTick;
                object = vaGuberGetObjectByUID_Metropolis(
                    MS_I32(packet, 0x14));
                vtable = (unsigned char *)MS_PTR(object, 0x14);
                getMoby = *(Moby *(**)(void *))(vtable + 0x10);
                target = getMoby(object);
                if (target != 0 && MS_U8(target, 0x20) != 0xFEu &&
                    MS_U8(target, 0x20) != 0xFDu &&
                    !(20.0f < vecDistance_Metropolis(
                        mine->position, target->position))) {
                    if ((MS_U8(mine, 0x20) & 0x10u) != 0) {
                        MS_PTR(pvars, 0x54) = target;
                        MS_I32(pvars, 0x58) = 600;
                    } else {
                        MS_U8(mine, 0x20) |= 0x10u;
                        vaSoundMobyPlayFunc_Metropolis(0, 0, mine);
                        MS_PTR(pvars, 0x54) = target;
                        MS_I32(pvars, 0x48) = 7;
                        MS_I32(pvars, 0x58) = 600;
                        MS_S16(pvars, 0x52) = 1;
                        MS_I32(pvars, 0x40) = 0;
                    }
                }
            }
        } else if (eventType == 0x10u) {
            if (MS_I32(packet, 0x14) == 0)
                MS_U8(mine, 0xBC) = 1;
            else
                MS_I32(pvars, 0x5C) = -1;
            mine->updateDist = (char)0xFF;
        } else if (eventType == 0x40u) {
            float packetPosition[4];

            packetPosition[0] = MS_F32(packet, 0x00);
            packetPosition[1] = MS_F32(packet, 0x04);
            packetPosition[2] = MS_F32(packet, 0x08);
            packetPosition[3] = 0.0f;
            if (15.0f < vecDistanceSquared_Metropolis(
                    mine->position, packetPosition)) {
                mine->updateDist = (char)0xFF;
                MS_U8(mine, 0xBC) = 1;
                if (g_vaPlayerStructArray_Metropolis[playerIndex] != 0)
                    playerRememberMineShotShortId_Metropolis(
                        g_vaPlayerStructArray_Metropolis[playerIndex],
                        (short)shortId);
            }
        }
    }
}
