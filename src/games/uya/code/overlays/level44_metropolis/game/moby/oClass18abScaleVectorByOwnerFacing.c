// shelf-compile-profile: g8_opt_stack_fpu2_ps2eeas_g8

extern float vaFastArcTan_Metropolis(float x, float y);
extern float angleAbsDelta_Metropolis(float a, float b);
extern float vecLength_Metropolis(const float *vector);
extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);

void oClass18abScaleVectorByOwnerFacing_Metropolis(
    const void *ownerMemory, float *vector)
{
    const unsigned char *owner = (const unsigned char *)ownerMemory;
    const float maximumDelta = 1.8325957f;
    float vectorAngle = vaFastArcTan_Metropolis(vector[0], vector[1]);
    float delta = angleAbsDelta_Metropolis(
        *(const float *)(owner + 0xb8), vectorAngle);
    float length;
    float scale;

    if (delta > maximumDelta)
        delta = maximumDelta;
    length = vecLength_Metropolis(vector);
    scale = ((maximumDelta - delta) / maximumDelta) * 0.3f + 0.7f;
    vecNormalizeToLength_Metropolis(vector, vector, length * scale);
}
