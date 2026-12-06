/* Player post-animation movement tick and late aim-tweaker refresh (Task 13,
 * semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void metropolisRecoveredDirectCall_0043a450(int slot);
extern void cameraClearPlayerAuxContextValue98_Metropolis(int slot);
extern int playerResolveMovementStanceMode_Metropolis(unsigned char *p);
extern void playerRecordPositionHistorySample_Metropolis(unsigned char *p);
extern void matrixFromEuler4x4_Metropolis(float *matrix, const float *euler);
extern void matrixInitIdentity4x4_Metropolis(float *matrix);
extern void matrixTranspose3x3To4x4_Metropolis(float *dst, const float *src);
extern void playerUpdateMovementTuning_Metropolis(unsigned char *p);
extern void playerUpdateForwardProbe_Metropolis(unsigned char *p);
extern void playerTickMovementStateTimers_Metropolis(unsigned char *p);
extern int vaCollLineFix_Metropolis(const float *from, const float *to, int flags,
                                    void *moby, int e);
extern void vaHurtPlayerFunc_Metropolis(unsigned char *p, int amount);
extern void playerRequestDeath_Metropolis(unsigned char *p, int reason);
extern float vaFastArcTan_Metropolis(float dy, float dx);
extern float angleSubWrapPi_Metropolis(float a, float b);

extern unsigned char g_obfStoreA[];   /* 0x3b6fe0 */

#define P_POSITION       0x00A0
#define P_PREV_POSITION  0x0100
#define P_MATRIX_A       0x0020
#define P_MOVEMENT_SPACE 0x0060
#define P_EULER          0x00B0
#define P_FACING         0x00B8
#define P_AIM_BASE       0x0290
#define P_AIM_STANCE     0x0216
#define P_HIST_INDEX     0x2340
#define P_HIST_COUNT     0x2344
#define P_HIST_YAW       0x1FC0
#define P_MARKER_A       0x19E4
#define P_MARKER_B       0x19E6
#define P_IS_LOCAL       0x1A14
#define P_MOBY           0x2524
#define P_ROSTER_SLOT    0x24C9
#define P_SOUND_ENABLE   0x04A0
#define P_SLOT_KIND      0x0474
#define P_SLOT_WEAPON_ID 0x0478

#define STATE_VEHICLE     0x31
#define STATE_JUMP_ATTACK 0x14

#define HISTORY_ENTRIES 32

static unsigned int decodeA5(const unsigned char *field)
{
    unsigned char buf[8];
    unsigned int marker = *field;
    unsigned int row;
    unsigned int key;
    int i;
    int step;

    if (marker == 0) {
        return 0;
    }
    row = ((unsigned int)(field - (const unsigned char *)0) - marker) & 7;
    for (i = 0, step = 0; step < 40; i++, step += 5) {
        buf[i] = g_obfStoreA[((row + step) & 7) * 255 + marker + 1];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    return *(unsigned int *)&buf[4] ^ key;
}

/* playerUpdatePostAnimationMovement  165 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The movement half of the per-frame player tick: snapshot, stance, basis rebuild,
 * three subsystem calls, and a crush check.
 *
 * ## Local-only work brackets the shared work
 *
 * `+0x1a14` is tested **three times**, at the top, in the middle and near the end,
 * each guarding a different block. The camera aux-context calls at the very start and
 * the very end pair up around everything else -- one sets, one clears -- so a remote
 * player runs the middle section only.
 *
 * ## The position snapshot happens before the stance resolve, and both write +0x100
 *
 * The quadword at `+0xa0` is copied to `+0x100` and then
 * `playerResolveMovementStanceMode` runs, whose byte result lands in `+0x1a06` -- the
 * movement-space mode every vector helper in this cluster branches on. So the mode is
 * decided once per frame, here, and everything downstream reads it.
 *
 * ## A second 32-entry history ring, separate from the position one
 *
 * `+0x2340`/`+0x2344` index and count, with the facing yaw written into
 * `+0x1fc0 + index*4`. Same signed-modulo wrap and same 32-entry cap as
 * `playerRecordPositionHistorySample`, which is then called immediately after -- so
 * the player keeps two parallel histories, positions and facings, advanced by two
 * separate index pairs on the same frame.
 *
 * That is worth stating: the two rings can drift apart if either function is called
 * without the other.
 *
 * ## The basis is rebuilt as identity-then-transpose, not as a product
 *
 * `matrixFromEuler4x4(+0x20, +0xb0)`, `matrixInitIdentity4x4(+0x60)`, then
 * `matrixTranspose3x3To4x4(+0x60, +0x20)`. So `+0x60` is the transpose of `+0x20`
 * and the identity init is dead -- overwritten in full by the transpose. Reproduced;
 * the call is two instructions and removing it changes the frame.
 *
 * ## The crush check is two state gates and a line cast
 *
 * Only when `+0x216` is set, the primary marker is **not** 0x31 (vehicle) and the
 * secondary marker **is** 0x14 (jump attack) does a `vaCollLineFix` run from the
 * stack copy of `+0xe0` to `+0xe0` itself. A hit costs 15 damage, forces state 118,
 * and requests death.
 *
 * So death-by-crush is reachable only in jump-attack, out of a vehicle, and the
 * damage and the death request are both issued -- not one or the other.
 */
void playerUpdatePostAnimationMovement_Metropolis(unsigned char *p)
{
    float from[4];
    int index;
    int count;
    int (*hook)(unsigned char *, int, int, int, int);

    if (p[P_IS_LOCAL] != 0) {
        metropolisRecoveredDirectCall_0043a450(p[P_ROSTER_SLOT]);
    }

    *(long long *)(p + P_PREV_POSITION) = *(long long *)(p + P_POSITION);
    *(long long *)(p + P_PREV_POSITION + 8) = *(long long *)(p + P_POSITION + 8);

    p[0x1A06] = (unsigned char)playerResolveMovementStanceMode_Metropolis(p);
    *(int *)(p + 0x0200) = 0;

    {
        void (*stance)(unsigned char *) =
            *(void (**)(unsigned char *))(*(unsigned char **)(p + 0x14) + 0x2C);

        stance(p);
    }

    if (p[P_IS_LOCAL] != 0) {
        from[0] = *(float *)(p + 0x00E0);
        from[1] = *(float *)(p + 0x00E4);
        from[2] = *(float *)(p + 0x00E8);
        from[3] = *(float *)(p + 0x00EC);

        index = *(int *)(p + P_HIST_INDEX);
        *(float *)(p + P_HIST_YAW + index * 4) = *(float *)(p + P_FACING);

        index = *(int *)(p + P_HIST_INDEX);
        count = *(int *)(p + P_HIST_COUNT);
        *(int *)(p + P_HIST_COUNT) = count + 1;
        *(int *)(p + P_HIST_INDEX) = (index + 1) % HISTORY_ENTRIES;
        if (count + 1 >= HISTORY_ENTRIES + 1) {
            *(int *)(p + P_HIST_COUNT) = HISTORY_ENTRIES;
        }
        playerRecordPositionHistorySample_Metropolis(p);
    }

    matrixFromEuler4x4_Metropolis((float *)(p + P_MATRIX_A),
                                  (const float *)(p + P_EULER));
    matrixInitIdentity4x4_Metropolis((float *)(p + P_MOVEMENT_SPACE));
    matrixTranspose3x3To4x4_Metropolis((float *)(p + P_MOVEMENT_SPACE),
                                       (const float *)(p + P_MATRIX_A));

    playerUpdateMovementTuning_Metropolis(p);
    playerUpdateForwardProbe_Metropolis(p);
    playerTickMovementStateTimers_Metropolis(p);

    if (p[P_IS_LOCAL] == 0) {
        return;
    }
    if (p[P_AIM_STANCE] == 0) {
        return;
    }
    if (decodeA5(p + P_MARKER_A) == STATE_VEHICLE) {
        return;
    }
    if (decodeA5(p + P_MARKER_B) != STATE_JUMP_ATTACK) {
        return;
    }
    if (vaCollLineFix_Metropolis(from, (const float *)(p + 0x00E0), 2,
                                 *(void **)(p + P_MOBY), 0) == 0) {
        return;
    }

    vaHurtPlayerFunc_Metropolis(p, 15);

    hook = *(int (**)(unsigned char *, int, int, int, int))(
        *(unsigned char **)(p + 0x14) + 0x34);
    hook(p, 118, 0, 0, 0);

    playerRequestDeath_Metropolis(p, 1);
    cameraClearPlayerAuxContextValue98_Metropolis(p[P_ROSTER_SLOT]);
}

/* playerRefreshLateAimTweakers  157 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Drives six aim tweakers from a six-float aim vector, with six magnitude gates in
 * front and two clamped angles behind.
 *
 * ## The doubleword at +0x1a08 is tested with a 40-bit mask
 *
 * `ld` then `and` against `0xffff << 24` -- so bits 24..39 of a 64-bit field, which
 * straddles the word boundary at +0x1a0c. A non-zero result skips the tweaker writes
 * entirely. Reading it as two words would need two loads and two masks; the original
 * needs one of each because the EE has 64-bit integer registers.
 *
 * ## Weapons 6 and 12 get an extra scale written first
 *
 * When slot 0 holds weapon 6 or 12, `+0xf9c` takes 0.1 before anything else. Every
 * other weapon leaves it alone. The pair 6/12 appears elsewhere in this cluster
 * (`playerDeactivateWeaponMobySlot`'s tail), so they are a related weapon family.
 *
 * ## Six magnitude gates, and the first two use a different threshold
 *
 * `|+0x290|` and `|+0x294|` against 0.015, then `|+0x298|` through `|+0x2a4|`
 * against 0.0175. Any one exceeding its threshold jumps to the tweaker path; all six
 * below it returns. So the gate is a disjunction written as six early-outs, and the
 * two thresholds differ by axis pair.
 *
 * ## `+0x2d8 == 1` aborts after the gates have already passed
 *
 * Checked only on the path where a magnitude fired, so it is a suppressor for the
 * active case rather than an early exit. Reproduced in that position.
 *
 * ## Two angles, clamped asymmetrically
 *
 * `atan2(0.2, +0x290) * 1.2` and `-atan2(0.2, +0x294) * 1.2`, each clamped to
 * [-0.1745, 0.1745] (10 degrees) -- but the **first is also clamped against pi/2
 * before the 10-degree clamp**, and the second against -pi/2 after. Three clamps
 * across two values, in two different orders. Reproduced exactly; collapsing them
 * into one symmetric clamp changes the result whenever the raw angle exceeds pi/2.
 *
 * ## Four negations land in four different tweaker slots
 *
 * `+0xa84`, `+0xb34`, `+0xbe0`, `+0xc90` -- 0xb0 apart, so consecutive tweaker
 * records, each receiving a negated component. The negations are not a sign
 * convention on the source: `+0x298` and `+0x29c` are negated on the way in and
 * `+0x2a0`/`+0x2a4` produce negated outputs, so the four differ in *where* the minus
 * sits.
 */
void playerRefreshLateAimTweakers_Metropolis(unsigned char *p)
{
    float a;
    float b;

    if (*(int *)(p + P_SOUND_ENABLE) != 0) {
        *(float *)(p + 0x0B7C) = 0.00999f;
        *(float *)(p + 0x0ACC) = 0.00999f;
    }

    if ((*(long long *)(p + 0x1A08) & (0xFFFFLL << 24)) != 0) {
        return;
    }

    if (*(int *)(p + P_SLOT_KIND) == 2
        && (*(int *)(p + P_SLOT_WEAPON_ID) == 6
            || *(int *)(p + P_SLOT_WEAPON_ID) == 12)) {
        *(float *)(p + 0x0F9C) = 0.1f;
    }

    if (!(0.015f < ((*(float *)(p + P_AIM_BASE) < 0.0f)
                        ? -*(float *)(p + P_AIM_BASE)
                        : *(float *)(p + P_AIM_BASE)))
        && !(0.015f < ((*(float *)(p + P_AIM_BASE + 4) < 0.0f)
                           ? -*(float *)(p + P_AIM_BASE + 4)
                           : *(float *)(p + P_AIM_BASE + 4)))
        && !(0.0175f < ((*(float *)(p + P_AIM_BASE + 8) < 0.0f)
                            ? -*(float *)(p + P_AIM_BASE + 8)
                            : *(float *)(p + P_AIM_BASE + 8)))
        && !(0.0175f < ((*(float *)(p + P_AIM_BASE + 12) < 0.0f)
                            ? -*(float *)(p + P_AIM_BASE + 12)
                            : *(float *)(p + P_AIM_BASE + 12)))
        && !(0.0175f < ((*(float *)(p + P_AIM_BASE + 16) < 0.0f)
                            ? -*(float *)(p + P_AIM_BASE + 16)
                            : *(float *)(p + P_AIM_BASE + 16)))
        && !(0.0175f < ((*(float *)(p + P_AIM_BASE + 20) < 0.0f)
                            ? -*(float *)(p + P_AIM_BASE + 20)
                            : *(float *)(p + P_AIM_BASE + 20)))) {
        return;
    }

    if (*(short *)(p + 0x02D8) == 1) {
        return;
    }

    *(float *)(p + 0x0A84) = -*(float *)(p + P_AIM_BASE + 8);
    *(float *)(p + 0x0B34) = -*(float *)(p + P_AIM_BASE + 12);

    a = vaFastArcTan_Metropolis(0.2f, *(float *)(p + P_AIM_BASE)) * 1.2f;
    b = -vaFastArcTan_Metropolis(0.2f, *(float *)(p + P_AIM_BASE + 4)) * 1.2f;

    if (1.57079637f < a) {
        a = 1.57079637f;
    }
    if (a < -0.17453f) {
        a = -0.17453f;
    }
    if (0.17453f < b) {
        b = 0.17453f;
    }
    if (b < -1.57079637f) {
        b = -1.57079637f;
    }

    *(float *)(p + 0x0BE0) = a;
    *(float *)(p + 0x0C90) = b;

    *(float *)(p + 0x0A80) =
        -angleSubWrapPi_Metropolis(*(float *)(p + P_AIM_BASE + 16), -a);
    *(float *)(p + 0x0B30) =
        -angleSubWrapPi_Metropolis(*(float *)(p + P_AIM_BASE + 20), -b);
}
