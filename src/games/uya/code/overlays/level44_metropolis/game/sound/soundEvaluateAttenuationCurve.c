// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct {
    char pad[8];
    int low, high;
    char reserved[9];
    unsigned char flags;
} Sound;

extern int modeAllowsNetworkedGameplaySystems_Metropolis(void);

int soundEvaluateAttenuationCurve_Metropolis(Sound *sound, int curved, float distance,
                                               float near, float far)
{
    int result;
    int low = sound->low;

    if (modeAllowsNetworkedGameplaySystems_Metropolis())
        low = 0;

    if ((sound->flags & 1) || curved) {
        float left, span;

        if (distance <= near) {
            result = sound->high;
            goto done;
        }
        if (distance >= far)
            return low;

        left = far - distance;
        span = far - near;
        return low + (int)(left * left * (sound->high - low) / (span * span));
    } else {
        if (distance <= near) {
            result = sound->high;
            goto done;
        }
        if (distance >= far)
            return low;
        return low + (int)((far - distance) * (sound->high - low) / (far - near));
    }

done:
    return result;
}
