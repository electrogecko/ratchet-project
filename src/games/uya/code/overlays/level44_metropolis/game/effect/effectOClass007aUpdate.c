// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));

typedef struct {
    Vector motion;
    float pitch, yaw;
    short life, duration;
    float scale;
    int sparse, collision;
} State;

typedef struct {
    u8 pad[16];
    Vector pos;
    u8 pad1[12];
    float scale;
    u8 pad2[56];
    State *data;
    u8 pad3[80], mode, pad4[51];
    float pitch, yaw;
} Effect;

typedef struct { int values[4]; } Palette;

extern Palette D_00246890;
extern float D_0025BA40[];
extern int randomIntMod_Metropolis(int);
extern float randomFloatRange_Metropolis(float, float);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern int packRgbBytesMaybeSwap_Metropolis(int, int);
extern void vaPartType04Spawn_Metropolis(float *, float *, int, int, int, int, int, int);
extern float angleAddWrapPi_Metropolis(float, float);
extern int vaCollLineFix_Metropolis(float *, float *, int, Effect *, int);
extern void vecReflectAcrossNormalIfIncoming_Metropolis(float *, float *, float *);
extern float vecLength_Metropolis(float *);
extern void mobyEffectMotionOffsetAlongAxis_Metropolis(Effect *, float *, float *, float);
extern void vaMobyDeleteFunc_Metropolis(Effect *);
extern int vaFastDecTimeShort_Metropolis(short *);

void effectOClass007aUpdate_Metropolis(Effect *obj)
{
    State *state = obj->data;
    int spawn = 1;

    if (state->sparse && randomIntMod_Metropolis(2))
        spawn = 0;
    if ((obj->mode & 1) && spawn) {
        Palette palette = D_00246890;
        Vector velocity;
        Vector random;

        *(UyaQuadword *)random = 0;
        random[0] = randomFloatRange_Metropolis(-1.0f, 1.0f);
        random[1] = randomFloatRange_Metropolis(-1.0f, 1.0f);
        random[2] = randomFloatRange_Metropolis(-1.0f, 1.0f);
        *(UyaQuadword *)velocity = *(UyaQuadword *)random;
        vecNormalizeToLength_Metropolis(velocity, velocity, 1.0f / 60.0f);

        if (obj->mode & 0xfe) {
            int first = packRgbBytesMaybeSwap_Metropolis(palette.values[randomIntMod_Metropolis(4)], obj->mode >> 1);
            int last = packRgbBytesMaybeSwap_Metropolis(20479, obj->mode >> 1);
            vaPartType04Spawn_Metropolis(obj->pos, velocity, first, last, 45, 50, 120, 1);
        } else {
            vaPartType04Spawn_Metropolis(obj->pos, velocity, palette.values[randomIntMod_Metropolis(4)],
                                         20479, 45, 50, 120, 1);
        }
    }

    obj->pitch = angleAddWrapPi_Metropolis(obj->pitch, state->pitch);
    obj->yaw = angleAddWrapPi_Metropolis(obj->yaw, state->yaw);
    if (state->collision) {
        Vector prev;

        *(UyaQuadword *)prev = *(UyaQuadword *)obj->pos;
        storeLoadedSumXYZ(obj->pos, obj->pos, state->motion);
        if (vaCollLineFix_Metropolis(prev, obj->pos, 16, obj, 0)) {
            vecReflectAcrossNormalIfIncoming_Metropolis(state->motion, state->motion, D_0025BA40);
            vecNormalizeToLength_Metropolis(state->motion, state->motion,
                                           vecLength_Metropolis(state->motion) * 0.8f);
        }
    } else {
        UyaQuadword point = loadVector(obj->pos);
        UyaQuadword motion = loadVector(state->motion);

        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(point) : "j"(motion));
        storeVector(obj->pos, point);
    }

    mobyEffectMotionOffsetAlongAxis_Metropolis(obj, state->motion, state->motion, 0.00405555591f);
    if (obj->pos[0] < 0 || obj->pos[1] < 0 || obj->pos[2] < 0) {
        vaMobyDeleteFunc_Metropolis(obj);
        return;
    }

    if (state->life < state->duration / 4)
        obj->scale = state->scale * state->life / (state->duration / 4);
    if (vaFastDecTimeShort_Metropolis(&state->life))
        vaMobyDeleteFunc_Metropolis(obj);
}
