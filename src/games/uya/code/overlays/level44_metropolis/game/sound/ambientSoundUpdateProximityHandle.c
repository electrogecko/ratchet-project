// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned char u8;
typedef struct {
    int sound, minDelay, maxDelay, timer, handle, enabled;
} Settings;
typedef struct {
    int pad[2];
    Settings *settings;
    float range;
    u8 gap[48];
    float position[4];
} Source;

extern float D_00249FC0[];
extern u8 D_001FE1A0[];
extern u8 *D_002481EC;
extern float vecDistance_Metropolis(float *, float *);
extern int vaFastDecTimeInt_Metropolis(int *);
extern int soundPlayAttachedToMoby_Metropolis(int, int, Source *, int);
extern int randomIntMod_Metropolis(int);
extern void soundStopHandle_Metropolis(int);

void ambientSoundUpdateProximityHandle_Metropolis(Source *src)
{
    Settings *p = src->settings;
    float distance;
    int flags = 0;
    register u8 *entry __asm__("$3");

    if (!p->enabled || p->sound < 0)
        return;

    distance = vecDistance_Metropolis(D_00249FC0, src->position);
    if (distance < src->range) {
        if (D_002481EC[p->sound * 32 + 24])
            flags |= 4;
        entry = D_001FE1A0 + p->handle * 128;
        if (*(Source **)(entry + 256) == src && entry[208])
            return;

        if (vaFastDecTimeInt_Metropolis(&p->timer)) {
            p->handle = soundPlayAttachedToMoby_Metropolis(p->sound, flags, src, 1024);
            if (p->maxDelay > 0)
                p->timer = (int)((p->minDelay + randomIntMod_Metropolis(p->maxDelay - p->minDelay)) * 60.0f);
        }
    } else if (distance > src->range + 1.0f) {
        if (p->handle != -1) {
            entry = D_001FE1A0 + p->handle * 128;
            if (*(Source **)(entry + 256) == src && entry[208])
                soundStopHandle_Metropolis(p->handle);
        }
        p->handle = -1;
    }
}
