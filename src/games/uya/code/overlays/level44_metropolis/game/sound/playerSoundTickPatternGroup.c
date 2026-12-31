// shelf-compile-profile: g8_opt_stack_noczd_ps2eeas_g8

typedef unsigned char u8;
typedef struct {
    u8 id, loop, output, modulate;
    short wait, life, tick, rise, fall;
    u8 range, base;
} Sound;
extern Sound D_00249A80[][8];

extern float vaFastCosf_Metropolis(float);

int playerSoundTickPatternGroup_Metropolis(int *result, u8 *player)
{
    int scale[2], scales[2], counts[2];
    int channel = 0, active = 0, i;

    if (player) {
        if (player[1367] == 255)
            return 0;
        channel = player[1356] * 4 + player[1367];
    }

    for (i = 0; i < 2; i++) {
        result[i] = 0;
        scale[i] = 0;
        scales[i] = 0;
        counts[i] = 0;
    }

    for (i = 0; i < 8; i++) {
        Sound *p = &D_00249A80[channel][i];
        int phase, value;

        if (!p->id)
            continue;
        active++;
        if (!p->loop && p->life-- <= 0)
            p->id = 0;
        if (p->wait) {
            p->wait--;
            continue;
        }

        value = 0;
        phase = ++p->tick % (p->rise + p->fall);
        switch (p->id) {
        case 0:
            break;
        case 1:
            if (phase < p->rise)
                value = p->range + p->base;
            else
                value = p->base;
            break;
        case 2:
            if (phase < p->rise)
                value = p->range * phase / p->rise;
            else
                value = p->range * (p->fall + p->rise - phase) / p->fall;
            value += p->base;
            break;
        case 3:
            if (phase < p->rise)
                value = p->range * phase / p->rise + p->base;
            break;
        case 4:
            if (phase >= p->rise)
                value = p->range * (p->fall + p->rise - phase) / p->fall + p->base;
            break;
        case 5: {
            float angle;
            if (phase < p->fall)
                angle = phase * 3.14159265f / p->fall;
            else
                angle = 3.14159265f - (phase - p->fall) * 3.14159265f / p->rise;
            value = (int)((vaFastCosf_Metropolis(angle) * p->range + p->range) * .5f) + p->base;
            if (value > 255)
                value = 255;
            break;
        }
        }

        if (p->modulate) {
            scale[p->output] += value;
            scales[p->output]++;
        } else {
            result[p->output] += value;
            counts[p->output]++;
        }
    }

    for (i = 0; i < 2; i++) {
        if (counts[i])
            result[i] /= counts[i];
        if (scales[i]) {
            scale[i] /= scales[i];
            result[i] = result[i] * scale[i] / 255;
        }
    }

    return active;
}
