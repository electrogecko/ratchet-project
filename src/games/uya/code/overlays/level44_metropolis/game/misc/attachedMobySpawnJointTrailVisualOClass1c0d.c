// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
extern void effectMotionLocalOffsetToWorld_Metropolis(void *, float *, float, float, float);
extern void attachedMobyCreateTrailVisualOClass1c0d_Metropolis(void *, float *, int, int, float, float, float, int, int, float, float, int);

void attachedMobySpawnJointTrailVisualOClass1c0d_Metropolis(void *moby, int a1, int a2, int a3, float f12, float f13)
{
    float pos[4];
    effectMotionLocalOffsetToWorld_Metropolis(moby, pos, 0.35f, 0.0f, f13);
    attachedMobyCreateTrailVisualOClass1c0d_Metropolis(moby, pos, a3, 1, 0.2f, 1.0f, 0.0033333337f, a1, a2, f12, 0.0f, 1);
}
