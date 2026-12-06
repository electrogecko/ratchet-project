/* Gatling-turret damage authority and target-handle resolution.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

extern unsigned char *vaBEGIN_MOBY_PTR_Metropolis;
extern unsigned char vaPlayerObfuscateAddr_Metropolis[];
extern float D_34F4D8[];
extern int D_2412AC;
extern unsigned char *D_2417C0;
extern const Vec4 D_242AB0;

extern int randomIntMod_Metropolis(int modulus);
extern int gatlingTurretIsLinkedControlMoby_Metropolis(void *moby);
extern int gatlingTurretHasQueuedTargetEvent_Metropolis(Moby *moby);
extern int gatlingTurretHasQueuedDestroyedEvent_Metropolis(Moby *moby);
extern void gatlingTurretQueueTargetEvent_Metropolis(Moby *moby, int handle);
extern void gatlingTurretQueueDestroyedEvent_Metropolis(
    Moby *moby, const void *contributionBytes);
extern void gatlingTurretQueueDamageEvent_Metropolis(
    float damageAmount, Moby *moby, const void *contributionBytes);
extern float gatlingTurretReadPendingDamageEvent_Metropolis(
    Moby *moby, void *contributionBytes);
extern void gatlingTurretClearTargetSuppression_Metropolis(Moby *moby);
extern void *gatlingTurretFindClosestPlayerTarget_Metropolis(
    Moby *moby, void *pvars, const float *jointPosition);
extern int gatlingTurretTargetLineBlocked_Metropolis(
    const float *origin, const float *target, const void *targetObject);
extern void mobyGetJointWorldPosition_Metropolis(
    Moby *moby, int joint, float *outPosition);
extern void guiResolvePlayerRelativeVector_Metropolis(
    void *player, const float *position, float *outVector);
extern int vaGuberGetUID_Metropolis(Moby *moby);
extern void *vaGuberGetObjectByMoby_Metropolis(Moby *moby);
extern void *vaGuberGetObjectByUID_Metropolis(int uid);
extern void *vehicleChildFindByOwner_Metropolis(Moby *owner);
extern void *vehicleChildFindByHandle_Metropolis(int handle);
extern int playerIsActiveOrRecentlyUpdated_Metropolis(void *player);
extern float vecDistanceSquared_Metropolis(const float *a, const float *b);
extern int vaMobyGetDamageFunc_Metropolis(Moby *moby, int mask, int peek);
extern float mobyEffectQueryStateValue_Metropolis(Moby *moby, int damageRecord);
extern void *vaGetDamager_Metropolis(void);
extern void memFill32_Metropolis(void *destination, unsigned int value, int bytes);
extern void mobyStartColorPulse_Metropolis(Moby *moby, void *pulse);
extern void mobySetStateAndRememberPrevious_Metropolis(
    Moby *moby, int state, int previousState);
extern int playerProbeNearestActiveCollisionVolume_Metropolis(
    const float *point, float *outDistanceSquared, float radius);
extern int vaSoundMobyPlayFunc_Metropolis(int sound, int flags, Moby *moby);
extern void sharedEffectBurstCreate_Metropolis(
    float f0, float f1, float f2, float f3, const float *position,
    int i01, int i02, int i03, int i04, int i05, int i06, int i07,
    int i08, int i09, int i10, int i11, int i12, int i13, int i14,
    int i15, int i16, int i17, int i18, int i19, int i20, int i21,
    int i22, int i23, int i24, int i25);
extern void mobySpawnImpactEffectUnlessStateObjectActive_Metropolis(
    float f12, float f13, float f14, float f15,
    float f16, float f17, float f18,
    void *moby, int i5, const Vec4 *vector, int i7,
    int i8, int i9, int i10, int i11);

#define GTR32(base, offset) (*(int *)((unsigned char *)(base) + (offset)))
#define GTR16(base, offset) (*(short *)((unsigned char *)(base) + (offset)))
#define GTRF(base, offset)  (*(float *)((unsigned char *)(base) + (offset)))
#define GTRP(base, offset)  (*(void **)((unsigned char *)(base) + (offset)))
#define GTRU8(base, offset) (*(unsigned char *)((unsigned char *)(base) + (offset)))

/* Player state words are stored behind an address-dependent eight-byte decode.
 * A zero marker is an exact decoded zero. Retail walks lanes 0,5,...35 and
 * therefore visits every lane once; the table is arranged in 255-byte columns.
 */
static unsigned int gatlingTurretDecodeGuardedPlayerWord(
    const unsigned char *field)
{
    union {
        unsigned char bytes[8];
        unsigned int words[2];
    } decoded;
    unsigned int marker = field[0];
    unsigned int fieldAddress = (unsigned int)(unsigned long)field;
    int step;

    if (marker == 0)
        return 0;
    for (step = 0; step < 40; step += 5) {
        unsigned int lane = ((fieldAddress - marker) & 7u) + step;

        decoded.bytes[step / 5] =
            vaPlayerObfuscateAddr_Metropolis[
                marker + 1u + (lane & 7u) * 0xFFu];
    }
    decoded.words[0] ^= fieldAddress;
    decoded.words[1] ^= decoded.words[0];
    return decoded.words[1];
}

/* gatlingTurretResolveTargetIndex_Metropolis  170 instructions
 * contract : choose a visible hostile player/vehicle and return its network handle
 * confidence: high
 * matchable: unlikely -- two guarded-word decodes retain address-coupled storage
 * risks    : selected guber/vehicle records and occupant pointers are trusted
 *
 * A non-forced call refuses to retarget while a handle is already installed.
 * Collision is disabled only around the closest-target search, then restored
 * from pClass +0x10. Family zero requires a valid UID, hostile team, and neither
 * guarded terminal state (0x14/0x31). Family three rejects terminal vehicles and
 * requires every present occupant considered by retail to be hostile.
 */
int gatlingTurretResolveTargetIndex_Metropolis(Moby *moby, int forceRetarget)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    int ownerTeam = GTR32(pvars, 0x27C);
    float unusedRelative[4];
    float jointPosition[4];
    Moby *target;

    guiResolvePlayerRelativeVector_Metropolis(
        0, moby->position, unusedRelative);
    mobyGetJointWorldPosition_Metropolis(moby, 3, jointPosition);
    if (!forceRetarget && GTR32(pvars, 0x220) != -1)
        return -1;

    GTRP(moby, 0x98) = 0;
    target = (Moby *)gatlingTurretFindClosestPlayerTarget_Metropolis(
        moby, pvars, jointPosition);
    GTRP(moby, 0x98) = GTRP(moby->pClass, 0x10);

    if (target != 0) {
        int uid = vaGuberGetUID_Metropolis(target);
        unsigned char *object =
            (unsigned char *)vaGuberGetObjectByMoby_Metropolis(target);

        if (object != 0) {
            switch (object[3] & 0x0F) {
            case 0:
                if (uid != -1 && GTR32(object, 0x2548) != ownerTeam &&
                    gatlingTurretDecodeGuardedPlayerWord(object + 0x19E6) != 0x14 &&
                    gatlingTurretDecodeGuardedPlayerWord(object + 0x19E4) != 0x31) {
                    return GTR32(object, 0);
                }
                break;

            case 3:
            {
                unsigned char *vehicle =
                    (unsigned char *)vehicleChildFindByOwner_Metropolis(target);
                Moby *owner = (Moby *)GTRP(vehicle, 0x2D0);
                unsigned char *pilot =
                    (unsigned char *)GTRP(vehicle, 0x2D8);
                unsigned char *candidate;

                if (GTRU8(owner, 0xBC) == 7 || GTRU8(owner, 0xBC) == 10)
                    break;
                if (pilot == 0) {
                    candidate = (unsigned char *)GTRP(vehicle, 0x2DC);
                    if (candidate == 0)
                        return -1;
                } else {
                    if (GTR32(pilot, 0x2548) == ownerTeam)
                        return -1;
                    candidate = (unsigned char *)GTRP(vehicle, 0x2DC);
                }
                if (candidate == 0 || GTR32(candidate, 0x2548) != ownerTeam)
                    return GTR32(vehicle, 0);
                break;
            }
            }
        }
    }
    return -1;
}

/* gatlingTurretValidateCurrentTarget_Metropolis  158 instructions
 * contract : validate the installed handle and acquire a replacement on failure
 * confidence: high
 * matchable: unlikely -- guarded decode and qword-like vector setup are semantic
 * risks    : family-three lookup is dereferenced without a null check; its active
 *            predicate is called for both occupant slots even when either is null
 *
 * Vehicle targets require a live nonterminal occupant. Family-zero targets must
 * resolve to a moby backed by a hostile, active player object outside state 0x14.
 * Every surviving target is range-checked, then traced with turret collision off.
 * Any failure invokes the resolver in forced mode rather than merely returning -1.
 */
unsigned int gatlingTurretValidateCurrentTarget_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    unsigned int handle = (unsigned int)GTR32(pvars, 0x220);
    unsigned int family = (handle >> 24) & 0x0Fu;
    float jointPosition[4];
    Moby *targetMoby = 0;

    mobyGetJointWorldPosition_Metropolis(moby, 3, jointPosition);
    if (family == 3) {
        unsigned char *vehicle =
            (unsigned char *)vehicleChildFindByHandle_Metropolis((int)handle);
        unsigned char *pilot = (unsigned char *)GTRP(vehicle, 0x2D8);
        unsigned char *passenger = (unsigned char *)GTRP(vehicle, 0x2DC);
        int pilotActive = playerIsActiveOrRecentlyUpdated_Metropolis(pilot);
        int passengerActive = playerIsActiveOrRecentlyUpdated_Metropolis(passenger);
        Moby *owner = (Moby *)GTRP(vehicle, 0x2D0);

        if (GTRU8(owner, 0xBC) != 7 && GTRU8(owner, 0xBC) != 10 &&
            (pilot != 0 || passenger != 0) &&
            (pilotActive != 0 || passengerActive != 0)) {
            targetMoby = owner;
        }
    } else {
        unsigned char *object =
            (unsigned char *)vaGuberGetObjectByUID_Metropolis((int)handle);

        if (object != 0) {
            void **vtable = *(void ***)(object + 0x14);
            Moby *(*getMoby)(void *) =
                (Moby *(*)(void *))vtable[0x10 / 4];

            targetMoby = getMoby(object);
        }
        if (targetMoby != 0 && family == 0) {
            unsigned char *player =
                (unsigned char *)targetMoby->guberMoby;

            if (player == 0 ||
                gatlingTurretDecodeGuardedPlayerWord(player + 0x19E6) == 0x14 ||
                GTR32(player, 0x2548) == GTR32(pvars, 0x27C) ||
                !playerIsActiveOrRecentlyUpdated_Metropolis(player)) {
                targetMoby = 0;
            }
        } else {
            targetMoby = 0;
        }
    }

    if (targetMoby == 0) {
        handle = 0xFFFFFFFFu;
    } else if (GTRF(pvars, 0x258) <
               vecDistanceSquared_Metropolis(
                   targetMoby->position, jointPosition)) {
        handle = 0xFFFFFFFFu;
    } else {
        float targetPosition[4];

        targetPosition[0] = targetMoby->bSphere[0] * 0.0009765625f;
        targetPosition[1] = targetMoby->bSphere[1] * 0.0009765625f;
        targetPosition[2] = targetMoby->bSphere[2] * 0.0009765625f;
        targetPosition[3] = 0.0f;
        GTRP(moby, 0x98) = 0;
        if (gatlingTurretTargetLineBlocked_Metropolis(
                jointPosition, targetPosition, targetMoby)) {
            handle = 0xFFFFFFFFu;
        }
        GTRP(moby, 0x98) = GTRP(moby->pClass, 0x10);
    }

    if (handle == 0xFFFFFFFFu)
        handle = (unsigned int)gatlingTurretResolveTargetIndex_Metropolis(moby, 1);
    return handle;
}

/* gatlingTurretDamageCallback_Metropolis  271 instructions
 * contract : retarget periodically and authoritatively aggregate turret damage
 * confidence: high
 * matchable: NO -- live-FCSR byte contribution and two wide effect ABIs
 * risks    : team indices, damage callbacks, contribution slots, and linked moby
 *            indices are trusted; prospective health is deliberately not stored
 *
 * Only master mode zero performs work. Target checks are spread across eight
 * address-derived frame phases and suppressed by an already queued target event.
 * Accepted damage is team-scaled, merged with a queued damage event, and credited
 * through one of eight wrapping byte counters. Nonlethal damage is requeued;
 * lethal prospective damage changes state immediately, emits effects only inside
 * an active collision volume, and queues destruction once. Collision damage is
 * reset to 0xff on every ordinary mode-zero exit.
 */
void gatlingTurretDamageCallback_Metropolis(Moby *moby, int masterMode)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    int damageRecord;
    float scaledDamage;

    if (masterMode != 0)
        return;
    if (GTR32(pvars, 0x228) != 0) {
        if (GTR32(pvars, 0x228) == 1) {
            gatlingTurretIsLinkedControlMoby_Metropolis(
                vaBEGIN_MOBY_PTR_Metropolis +
                    GTR32(pvars, 0x238) * 0x100);
        }
        return;
    }

    if (GTR32(pvars, 0x234) < D_2412AC &&
        ((D_2412AC & 7) == (((int)(unsigned long)moby >> 8) & 7))) {
        int resolved;

        GTR32(pvars, 0x234) = D_2412AC + randomIntMod_Metropolis(15) + 30;
        if (!gatlingTurretHasQueuedTargetEvent_Metropolis(moby)) {
            if (GTR32(pvars, 0x220) == -1)
                resolved = gatlingTurretResolveTargetIndex_Metropolis(moby, 0);
            else
                resolved = (int)gatlingTurretValidateCurrentTarget_Metropolis(moby);
            if (resolved != GTR32(pvars, 0x220))
                gatlingTurretQueueTargetEvent_Metropolis(moby, resolved);
        }
    }

    damageRecord = vaMobyGetDamageFunc_Metropolis(moby, 0x10000, 0);
    scaledDamage = mobyEffectQueryStateValue_Metropolis(moby, damageRecord);
    scaledDamage -=
        scaledDamage * D_34F4D8[GTR32(pvars, 0x27C)] * 0.5f;

    if (damageRecord != 0 && GTR32((void *)damageRecord, 0x20) != 0 &&
        GTRU8(D_2417C0, 0x18E) == 0) {
        unsigned char *damager = (unsigned char *)vaGetDamager_Metropolis();
        int shouldApply =
            GTRP(pvars, 0x230) != 0 && GTR32(pvars, 0x2A0) == 0;

        if (shouldApply && damager != 0) {
            unsigned char *vtable = (unsigned char *)GTRP(damager, 0x14);
            int (*allowsTeam)(void *, int) =
                *(int (**)(void *, int))(vtable + 0x1C);

            shouldApply =
                (allowsTeam(damager, GTR32(pvars, 0x27C)) ^ 1) & 0xFF;
        }
        if (shouldApply) {
            unsigned char contributionBytes[8];
            unsigned char *contributionOwner = 0;
            float pendingDamage;
            float prospectiveHealth;

            if (damager != 0 && (damager[3] & 0x0F) == 0)
                contributionOwner = damager;
            memFill32_Metropolis(contributionBytes, 0, 8);
            pendingDamage = gatlingTurretReadPendingDamageEvent_Metropolis(
                moby, contributionBytes);
            mobyStartColorPulse_Metropolis(moby, pvars + 0x70);
            if (contributionOwner != 0) {
                int slot = GTR32(contributionOwner, 0x2544);

                /* Retail cvt.w.s obeys the live FCSR; byte addition wraps. */
                contributionBytes[slot] =
                    (unsigned char)(contributionBytes[slot] +
                                    (int)scaledDamage);
            }

            prospectiveHealth =
                GTRF(pvars, 0x30) - (scaledDamage + pendingDamage);
            if (prospectiveHealth <= 0.0f)
                prospectiveHealth = 0.0f;
            if (prospectiveHealth == 0.0f) {
                float probePosition[4];

                mobySetStateAndRememberPrevious_Metropolis(moby, 5, -1);
                GTR32(pvars, 0x228) = 1;
                probePosition[0] = moby->position[0];
                probePosition[1] = moby->position[1];
                probePosition[2] = moby->position[2];
                probePosition[3] = 3.5f;
                if (playerProbeNearestActiveCollisionVolume_Metropolis(
                        probePosition, 0, (float)moby->updateDist) != -1) {
                    vaSoundMobyPlayFunc_Metropolis(1, 0, moby);
                    sharedEffectBurstCreate_Metropolis(
                        2.0f, 0.0f, 0.0f, 2.0f, moby->position,
                        1, 25, 20, 20, 20, 45, 2,
                        1, 1, 1, 0, 1, 1, 0x01010000, 0,
                        0x00388EF7, 0x000063F7, 0x00407FFF, 0x000020FF,
                        0x00008FFF, 0x003064FF, 0x7F60A0FF, 0x280000FF,
                        0x003064FF, 0);
                    mobySpawnImpactEffectUnlessStateObjectActive_Metropolis(
                        -1.0f, 3.0f, 7.0f, 6.0f, 12.0f, -1.0f, -1.0f,
                        moby, 511, &D_242AB0, 1, 35, 255, 180, 0);
                }
                if (!gatlingTurretHasQueuedDestroyedEvent_Metropolis(moby))
                    gatlingTurretQueueDestroyedEvent_Metropolis(
                        moby, contributionBytes);
            } else {
                gatlingTurretQueueDamageEvent_Metropolis(
                    scaledDamage + pendingDamage, moby, contributionBytes);
            }
        }
    }
    GTRU8(moby, 0xA8) = 0xFF;
}
