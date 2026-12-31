/* shelf-compile-profile: g8_opt_stack_ps2eeas */

/* 1a1b compact actor-event, damage, and near-camera visual update
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void effect1a1bProcessActorEvents_Metropolis(int actorUid, void *moby);
 /* 0x3e8e00 */
extern int effect1a1bApplyDamageAndMotion_Metropolis(void *moby, void *state,
                                                     int actorUid, int a, int b);
 /* 0x3ea238 */
extern float vecDistanceSquared_Metropolis(const float *a, const float *b);
 /* 0x4520d0 */
extern void mobyRefreshEffectFacingVector_Metropolis(void *moby);
          /* 0x476ed8 */
extern float vaGAME_CAMERA_Metropolis[4];
                                  /* 0x24a040 */

#define MOBY_POSITION 0x0010
#define MOBY_DRAWN    0x0031
#define MOBY_PVAR     0x0068
#define MOBY_SHADOW   0x006F
#define MOBY_GUBER    0x0090

/* effect1a1bUpdateCore  164 bytes / 41 instructions
 * contract : (void *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Actor UID is loaded from `moby->guber + 0`. Events run before damage. The damage helper receives
 * five integer lanes `(moby,pvars+0x130,uid,0,0)`; Ghidra drops the final two. A drawn moby refreshes
 * facing and forces shadow index 15 only inside squared camera distance 256 (16 world units).
 */
void effect1a1bUpdateCore_Metropolis(void *mobyPtr)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *pvars = *(unsigned char **)(moby + MOBY_PVAR);
    int actorUid = **(int **)(moby + MOBY_GUBER);

    effect1a1bProcessActorEvents_Metropolis(actorUid, moby);
    (void)effect1a1bApplyDamageAndMotion_Metropolis(moby, pvars + 0x130,
                                                     actorUid, 0, 0);
    if (moby[MOBY_DRAWN] != 0
        && vecDistanceSquared_Metropolis(vaGAME_CAMERA_Metropolis,
                                          (float *)(moby + MOBY_POSITION)) < 256.0f) {
        mobyRefreshEffectFacingVector_Metropolis(moby);
        moby[MOBY_SHADOW] = 0x0F;
    }
}