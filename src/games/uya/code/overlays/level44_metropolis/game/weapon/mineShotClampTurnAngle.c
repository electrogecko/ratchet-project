/* shelf-compile-profile: sony991111_g0_o2_plain */
extern float angleSubWrapPi_Metropolis(float lhs, float rhs);
extern float angleAddWrapPi_Metropolis(float lhs, float rhs);

float mineShotClampTurnAngle_Metropolis(float currentAngle, float targetAngle, float maxTurn)
{
    float delta = angleSubWrapPi_Metropolis(targetAngle, currentAngle);
    float selected = delta > 0.0f ? maxTurn : -maxTurn;
    float magnitude = __builtin_fabsf(delta);

    if (magnitude < selected) {
        selected = magnitude;
    } else {
        float negativeMagnitude = -magnitude;
        if (selected < negativeMagnitude) {
            selected = negativeMagnitude;
        }
    }
    return angleAddWrapPi_Metropolis(currentAngle, selected);
}
