// shelf-compile-profile: g8_opt_stack_nosplit_ps2eeas

extern void effect109dPromoteNextSiblingOnRelease_Metropolis(char *moby);
extern void effect109dOwnerTargetListRemove_Metropolis(void *moby, int owner);
extern unsigned char D_00242AB0[16];
extern void effectEmitImpactBurst_Metropolis(void *moby, int mask, const void *data, int alpha,
    int a, int b, int c, int d, int e, int f, float x0, float x1, float y0, float y1,
    float z0, float z1, float low, float high);
extern int vaSoundPlayByOClassFunc_Metropolis(int index, int arg, int moby, int oclass);
extern void mobyGetJointWorldPosition_Metropolis(void *moby, int joint, float *position);
extern void soundStopHandlesForOwner_Metropolis(void *owner, int mode);

void effect109dReleaseAndDetach_Metropolis(unsigned char *moby)
{
    unsigned char *state = *(unsigned char **)(moby + 104);
    float point[4] __attribute__((aligned(16)));

    if (*(int *)(state + 612) == 1337)
        effect109dPromoteNextSiblingOnRelease_Metropolis((char *)moby);
    effect109dOwnerTargetListRemove_Metropolis(moby, *(int *)(state + 772));

    effectEmitImpactBurst_Metropolis(moby, 63, D_00242AB0, 255, 180, 0, 0, 35, 0, 3,
        3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
    vaSoundPlayByOClassFunc_Metropolis(11, 0, (int)moby, 0x109d);
    mobyGetJointWorldPosition_Metropolis(moby, 0, point);

    *(int *)(moby + 152) = 0;
    *(unsigned short *)(moby + 52) = (*(unsigned short *)(moby + 52) | 0x41) & ~0x1000;
    soundStopHandlesForOwner_Metropolis(moby, 1);
}
