// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

#define MOBY_POSITION      0x0010
#define MOBY_STATE         0x0020   /* byte */
#define MOBY_DRAWN         0x0031   /* byte */
#define MOBY_MODEBITS      0x0034   /* halfword */
#define MOBY_PVAR          0x0068
#define MOBY_SHADOW_INDEX  0x006F   /* byte */
#define PV_COLOR_PULSE     0x0160
#define PV_GROUP_TAG       0x0264
#define GROUP_TAG          0x0539

extern void effect109dGroupCollectPathNodes_Metropolis(void *moby, int skipNearestBackfill);
extern int effect109dInitRuntimeState_Metropolis(void *moby, int actorUid);
extern void effectActorApplyDamageAndTimedState_Metropolis(void *moby, void *pulse,
                                                            int actorUid, int a, int b);
extern void effect109dProcessActorEvents_Metropolis(int actorUid, void *moby);
extern void mobyRefreshEffectFacingVector_Metropolis(void *moby);
extern float vecDistanceSquared_Metropolis(const float *a, const float *b);
extern float vaGAME_CAMERA_Metropolis[4];

int effect109dUpdateCore_Metropolis(void *moby, int actorUid)
{
    unsigned char *m = (unsigned char *)moby;
    unsigned char *pvars = *(unsigned char **)(m + MOBY_PVAR);
    unsigned short mode;

    if (m[MOBY_STATE] == 0) {
        /* Both incoming arguments are forwarded to the initializer. */
        if (effect109dInitRuntimeState_Metropolis(moby, actorUid) != 0) {
            return 1;
        }
        if (*(int *)(pvars + PV_GROUP_TAG) == GROUP_TAG) {
            effect109dGroupCollectPathNodes_Metropolis(moby, 0);
        }
    }

    mode = *(unsigned short *)(m + MOBY_MODEBITS);
    *(unsigned short *)(m + MOBY_MODEBITS) = (unsigned short)(mode | 0x1000);

    if (m[MOBY_DRAWN] != 0) {
        if (vecDistanceSquared_Metropolis(vaGAME_CAMERA_Metropolis,
                                          (const float *)(m + MOBY_POSITION)) < 256.0f) {
            mobyRefreshEffectFacingVector_Metropolis(moby);
            m[MOBY_SHADOW_INDEX] = 15;
        }
    }

    effectActorApplyDamageAndTimedState_Metropolis(moby, pvars + PV_COLOR_PULSE, actorUid, 0, 0);
    effect109dProcessActorEvents_Metropolis(actorUid, moby);
    return 0;
}
