// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef float Vector[4] __attribute__((aligned(16)));
typedef struct Moby Moby;

typedef struct {
    u8 pad[28];
    float *controller;
    u8 spare0[16];
    float values[14];
    u8 spare1[248];
    u8 spare2[4];
    short life, timer;
    int unused, counter, index, spare;
    float scale;
    int reserved, duration, delay, flags, arg;
} Child;

struct Moby {
    u8 pad[16];
    Vector pos;
    u8 state, pad1, type, pad2;
    u8 *config;
    u8 pad3[4];
    float size;
    u8 opacity, visible;
    u16 range, flags;
    u8 pad4[18];
    float scale;
    u8 pad5[24];
    void *classData;
    Child *child;
    u8 pad6[44];
    int model;
    u8 pad7[36];
    Vector basis[3], rotation;
};

extern u8 D_0026F8FD[];
extern u8 *D_0026DE00[];
extern void *D_0026E1C0[];
extern Moby *vaMobyCreateFunc_Metropolis(int, int);
extern void mobyInitFromOClass_Metropolis(Moby *, int);
extern float randomFloatRange_Metropolis(float, float);
extern float randomAngleRadians_Metropolis(void);
extern int randomIntRangeInclusive_Metropolis(int, int);
extern void mobyAttitudeSetControllerTuning_Metropolis(int, float, float, float, float);
extern void attachedMoby10aeChildListAdd_Metropolis(Moby *);
extern u8 *mobyGetPVarStateObject_Metropolis(Moby *);
extern void func_00474D00(Moby *, int, int);
extern void vaMobyDeleteFunc_Metropolis(Moby *);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(Moby *);

Moby *attachedMobySpawnOClass10aeChild_Metropolis(Moby *parent, int arg)
{
    Moby *obj = vaMobyCreateFunc_Metropolis(0x10ae, 512);

    if (obj) {
        Child *data = obj->child;
        int type = obj->type;
        u8 *state;

        mobyInitFromOClass_Metropolis(obj, 0x10ad);
        obj->type = D_0026F8FD[0];
        obj->config = D_0026DE00[obj->type];
        obj->classData = D_0026E1C0[type];
        obj->child = data;
        obj->opacity = 127;
        obj->range = 127;
        obj->visible = 1;
        obj->scale = randomFloatRange_Metropolis(0.85f, 1.15f);
        obj->size = *(float *)(obj->config + 36) * 0.9f;

        *(UyaQuadword *)obj->pos = *(UyaQuadword *)parent->pos;
        clearQuadword(obj->rotation);
        obj->rotation[2] = randomAngleRadians_Metropolis();

        {
            int maxLife = 300;

            obj->state = 0;
            /* Keep the state clear before the timer store in the call delay slot. */
            __asm__ ("" : "+r"(maxLife) : : "memory");
            data->timer = 0;
            data->life = randomIntRangeInclusive_Metropolis(120, maxLife);
        }
        data->duration = 600;
        data->delay = 30;
        data->arg = arg;
        data->counter = 0;
        data->flags = 0;
        obj->state = 4;

        {
            float *controller = data->values;

            data->controller = controller;
            data->values[13] = 0.5f;
            data->values[1] = 0.25f;
            data->values[0] = 0.45f;
            data->values[12] = 2.09439516f;
            data->values[11] = 0.00272222236f;
            data->values[2] = 0.75f;
            data->values[3] = 1.0f;
            data->values[4] = 1.57079633f;
            mobyAttitudeSetControllerTuning_Metropolis((int)obj,
                0.000555555569f, 0.0125000011f, 0.00349065871f, 0.209439531f);
        }
        attachedMoby10aeChildListAdd_Metropolis(obj);
        obj->model = *(int *)(obj->config + 16);
        data->scale = 4.0f;
        data->index = -1;

        state = mobyGetPVarStateObject_Metropolis(parent);
        state[23] = 143;
        if (obj->flags & 0x1000)
            func_00474D00(parent, 0, 3);
        if (state && state[14] == 1)
            state[14] = 2;
        else
            vaMobyDeleteFunc_Metropolis(parent);
        mobyRefreshTransformBoundsAndGrid_Metropolis(obj);
    }

    return obj;
}
