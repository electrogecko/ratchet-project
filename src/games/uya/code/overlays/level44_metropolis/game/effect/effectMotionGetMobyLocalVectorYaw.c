/* shelf-compile-profile: shared */

typedef unsigned int u128 __attribute__((mode(TI)));

struct MotionVec {
    float x;
    float y;
    float z;
    float w;
};

extern void effectMotionTransformVectorToMobyLocal_Metropolis(void *, struct MotionVec *, struct MotionVec *, void *);
extern float vaFastArcTan_Metropolis(float, float);

float effectMotionGetMobyLocalVectorYaw_Metropolis(void *moby, u128 *vec, void *unk)
{
    struct MotionVec local;

    *(u128 *)&local = *vec;
    effectMotionTransformVectorToMobyLocal_Metropolis(moby, &local, &local, unk);
    return vaFastArcTan_Metropolis(local.x, local.y);
}
