/* shelf-compile-profile: opt_stack */

struct UiScoreStatusMoby {
    unsigned char pad[248];
    float rot;
};

extern float angleAddWrapPi_Metropolis(float, float);

float uiScoreStatusGetMobyMapRotation_Metropolis(struct UiScoreStatusMoby *moby)
{
    return angleAddWrapPi_Metropolis(moby->rot, -1.57079637f);
}
