/* OClass 00a6 four-child activation and damage lifecycle
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char *vaBEGIN_MOBY_PTR_Metropolis;                    /* 0x2485dc */
extern int g_effect00a6ActivationPeriod;                               /* 0x2468a0 */
extern int g_effect00a6DamageCooldown;                                 /* 0x2468a4 */
extern void *vaMobyGetDamageFunc_Metropolis(void *moby, int mask,
                                             int mode);                 /* 0x477090 */
extern int vaFastDecTimeInt_Metropolis(int *timer);                    /* 0x451b78 */
extern void vaMobyDeleteFunc_Metropolis(void *moby);                   /* 0x46a7b0 */

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

#define MOBY_POSITION    0x0010
#define MOBY_STATE       0x0020
#define MOBY_PVAR        0x0068
#define MOBY_COLL_DAMAGE 0x00A8

/* effectOClass00a6Update  448 bytes / 112 instructions
 * contract : (void *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : four pvar indices are converted without `-1` or bounds checks
 *
 * ## STATE ZERO RESOLVES FOUR RAW MOBY INDICES ONCE
 *
 * Indices `+0x10,+0x14,+0x18,+0x1c` become pointers at `+0x20..+0x2c` using the global
 * 0x100-byte moby array. No sentinel checks exist. Activation timer `+0x04` receives the global
 * period and lives `+0x08` starts at three; the damage timer `+0x0c` is not initialized here.
 *
 * ## DAMAGE IS ACCEPTED ONLY WHEN THE COOLDOWN HAS ALREADY REACHED ZERO
 *
 * The damage timer decrements every state-one frame, even without damage. A nonnull damage record
 * acts only when the post-decrement field is zero: collDamage becomes `0xff`, lives decrements,
 * and cooldown reloads. Zero remaining lives deletes immediately.
 *
 * ## ONE STATE-0x50 CHILD ADVANCES PER PERIOD
 *
 * The activation timer decrements only while at least one of the four children is in state 0x50.
 * On expiry it reloads first, scans in slot order, advances the first match to 0x51, copies the
 * controller position to that child, sets its collDamage byte to `0xff`, and returns.
 */
void effectOClass00a6Update_Metropolis(void *mobyPtr)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *pvars = *(unsigned char **)(moby + MOBY_PVAR);
    unsigned char **children = (unsigned char **)(pvars + 0x20);
    void *damage;
    int i;

    if (moby[MOBY_STATE] == 0) {
        moby[MOBY_STATE] = 1;
        children[0] = vaBEGIN_MOBY_PTR_Metropolis + *(int *)(pvars + 0x10) * 0x100;
        children[1] = vaBEGIN_MOBY_PTR_Metropolis + *(int *)(pvars + 0x14) * 0x100;
        children[2] = vaBEGIN_MOBY_PTR_Metropolis + *(int *)(pvars + 0x18) * 0x100;
        children[3] = vaBEGIN_MOBY_PTR_Metropolis + *(int *)(pvars + 0x1C) * 0x100;
        *(int *)(pvars + 0x04) = g_effect00a6ActivationPeriod;
        *(int *)(pvars + 0x08) = 3;
        return;
    }
    if (moby[MOBY_STATE] != 1) {
        return;
    }

    damage = vaMobyGetDamageFunc_Metropolis(moby, 0x10000, 0);
    vaFastDecTimeInt_Metropolis((int *)(pvars + 0x0C));
    if (damage != 0 && *(int *)(pvars + 0x0C) == 0) {
        moby[MOBY_COLL_DAMAGE] = 0xFF;
        *(int *)(pvars + 0x08) -= 1;
        *(int *)(pvars + 0x0C) = g_effect00a6DamageCooldown;
        if (*(int *)(pvars + 0x08) < 1) {
            vaMobyDeleteFunc_Metropolis(moby);
            return;
        }
    }

    if (children[0][MOBY_STATE] == 0x50 || children[1][MOBY_STATE] == 0x50
        || children[2][MOBY_STATE] == 0x50 || children[3][MOBY_STATE] == 0x50) {
        if (vaFastDecTimeInt_Metropolis((int *)(pvars + 0x04)) != 0) {
            *(int *)(pvars + 0x04) = g_effect00a6ActivationPeriod;
            for (i = 0; i < 4; i++) {
                if (children[i][MOBY_STATE] == 0x50) {
                    children[i][MOBY_STATE] = 0x51;
                    *(Vec4 *)(children[i] + MOBY_POSITION) =
                        *(const Vec4 *)(moby + MOBY_POSITION);
                    children[i][MOBY_COLL_DAMAGE] = 0xFF;
                    return;
                }
            }
        }
    }
}
