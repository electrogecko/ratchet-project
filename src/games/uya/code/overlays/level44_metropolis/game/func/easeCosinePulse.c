/* shelf-compile-profile: sony991111_g0_o2_plain */
extern float vaFastCosf_Metropolis(float x);

float easeCosinePulse_Metropolis(float start, float end, float blend)
{
    if (blend == 0.0f) {
        return start;
    }
    if (blend != 1.0f) {
        return start + (end - start) * ((1.0f - vaFastCosf_Metropolis(blend * 3.1415927f)) * 0.5f);
    }
    return end;
}
