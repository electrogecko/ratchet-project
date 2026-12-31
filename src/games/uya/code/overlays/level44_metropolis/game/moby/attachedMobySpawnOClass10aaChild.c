// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef float Vector[4] __attribute__((aligned(16)));
typedef struct Moby Moby;

typedef struct {
    u8 pad[112];
    Moby *parent;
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
    u8 pad3[8], opacity, visible;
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

extern u8 D_0026F8D0[];
extern u8 *D_0026DE00[];
extern void *D_0026E1C0[];
extern int D_00242B40, D_00242B3C;
extern Moby *vaMobyCreateFunc_Metropolis(int, int);
extern void mobyInitFromOClass_Metropolis(Moby *, int);
extern float randomFloatRange_Metropolis(float, float);
extern void matrixCopy3x3To4x4_Metropolis(float *, float *);
extern void matrixExtractEulerLikeRotation_Metropolis(float *, float *);
extern float randomAngleRadians_Metropolis(void);
extern int randomIntRangeInclusive_Metropolis(int, int);
extern void effectChildListAdd_Metropolis(Moby *);
extern u8 *mobyGetPVarStateObject_Metropolis(Moby *);
extern void func_00474D00(Moby *, int, int);
extern void vaMobyDeleteFunc_Metropolis(Moby *);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(Moby *);

Moby *attachedMobySpawnOClass10aaChild_Metropolis(Moby *parent, int arg)
{
    Moby *obj = vaMobyCreateFunc_Metropolis(0x10aa, 160);

    if (obj) {
        Child *data = obj->child;
        int type = obj->type;
        u8 *state;

        /* Retain the allocated child block and original class data through reinitialization. */
        mobyInitFromOClass_Metropolis(obj, 0x1080);
        obj->type = D_0026F8D0[0];
        obj->config = D_0026DE00[obj->type];
        obj->classData = D_0026E1C0[type];
        obj->child = data;
        obj->opacity = 127;
        obj->range = 127;
        obj->visible = 1;
        obj->scale = randomFloatRange_Metropolis(0.85f, 1.15f);
        *(UyaQuadword *)obj->pos = *(UyaQuadword *)parent->pos;

        if (D_00242B40 || D_00242B3C) {
            Vector matrix[4];

            matrixCopy3x3To4x4_Metropolis(matrix[0], parent->basis[0]);
            matrixExtractEulerLikeRotation_Metropolis(matrix[0], obj->rotation);
        } else {
            clearQuadword(obj->rotation);
            obj->rotation[2] = randomAngleRadians_Metropolis();
        }

        obj->state = 0;
        data->timer = 0;
        data->life = randomIntRangeInclusive_Metropolis(120, 300);
        data->duration = 600;
        data->delay = 30;
        data->arg = arg;
        data->counter = 0;
        data->flags = 0;
        obj->state = 4;
        effectChildListAdd_Metropolis(obj);

        obj->model = *(int *)(obj->config + 16);
        data->scale = 1.0f;
        data->index = -1;

        state = mobyGetPVarStateObject_Metropolis(parent);
        state[23] = 9;
        if (obj->flags & 0x1000)
            func_00474D00(parent, 0, 3);
        if (state && state[14] == 1)
            state[14] = 2;
        else
            vaMobyDeleteFunc_Metropolis(parent);

        data->parent = parent;
        mobyRefreshTransformBoundsAndGrid_Metropolis(obj);
    }

    return obj;
}
