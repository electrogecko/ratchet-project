// shelf-compile-profile: g8_opt_stack_scriptedview_ps2eeas_g8

#include "metropolis_quadword.h"

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct { // 0x50
    /* 0x000 */ int duration;
    /* 0x004 */ int remaining;
    /* 0x008 */ char pad[20];
    /* 0x01c */ float spherical[3];
    /* 0x028 */ char tail[8];
    /* 0x030 */ Vector origin;
    /* 0x040 */ int param;
    /* 0x044 */ float blend;
    /* 0x048 */ float step;
} Path;

typedef struct { // 0x130
    /* 0x000 */ char pad[128];
    /* 0x080 */ Vector start;
    /* 0x090 */ Vector end;
    /* 0x0a0 */ char gap[64];
    /* 0x0e0 */ Path path;
} State;

typedef struct { // 0x90
    /* 0x000 */ char pad[48];
    /* 0x030 */ Vector eye;
    /* 0x040 */ Vector target;
    /* 0x050 */ char gap[32];
    /* 0x070 */ State *state;
    /* 0x074 */ char unused[9];
    /* 0x07d */ unsigned char active;
    /* 0x07e */ char extra[6];
    /* 0x084 */ short id;
    /* 0x086 */ short type;
    /* 0x088 */ unsigned char mode;
} Camera;

typedef struct { // 0x460
    /* 0x000 */ Vector eye;
    /* 0x010 */ Vector target;
    /* 0x020 */ char gap[368];
    /* 0x190 */ Vector origin;
    /* 0x1a0 */ char tail[704];
} View;

typedef struct { // 0x21
    /* 0x000 */ char pad[32];
    /* 0x020 */ unsigned char flag;
} Script;

typedef struct { // 0x20
    /* 0x000 */ char pad[28];
    /* 0x01c */ Script *script;
} ScriptSlot;

extern View D_0024A040[];
extern ScriptSlot *D_00247ED0;
extern Camera *cameraFindPlayerContextByMode_Metropolis(int, int);
extern void cameraActivateContext_Metropolis(Camera *, int);
extern int cameraVectorToSpherical_Metropolis(float *, const float *, const float *);

void cameraRequestScriptedMode_Metropolis(int index, float *eye, float *target,
        int mode, int duration, int param)
{
    Vector start, end, oldEye, oldTarget;
    Camera *cam = cameraFindPlayerContextByMode_Metropolis(index, 5);
    Script *script = D_00247ED0[cam->id].script;
    State *state;
    Path *path;

    /* Snapshot the request and previous view before activation. */
    *(UyaQuadword *)start = *(UyaQuadword *)eye;
    *(UyaQuadword *)end = *(UyaQuadword *)target;
    *(UyaQuadword *)oldEye = *(UyaQuadword *)D_0024A040[index].eye;
    *(UyaQuadword *)oldTarget = *(UyaQuadword *)D_0024A040[index].target;
    cameraActivateContext_Metropolis(cam, mode == 4);
    __asm__ ("" : "+r"(index));

    state = cam->state;
    path = &state->path;
    cam->active = 1;
    *(UyaQuadword *)cam->eye = *(UyaQuadword *)start;
    *(UyaQuadword *)D_0024A040[index].eye = *(UyaQuadword *)start;
    *(UyaQuadword *)cam->target = *(UyaQuadword *)end;
    *(UyaQuadword *)state->start = *(UyaQuadword *)start;
    *(UyaQuadword *)state->end = *(UyaQuadword *)end;
    path->param = param;
    cam->mode = mode;
    script->flag = 0;

    switch (mode) {
    case 3:
        __asm__ ("" : "+r"(index));
        path->blend = 1.f;
        path->step = 0.f;
        *(UyaQuadword *)cam->eye = *(UyaQuadword *)oldEye;
        *(UyaQuadword *)cam->target = *(UyaQuadword *)oldTarget;
        *(UyaQuadword *)state->path.origin = *(UyaQuadword *)D_0024A040[index].origin;
        cameraVectorToSpherical_Metropolis(path->spherical, oldEye, D_0024A040[index].origin);
        /* Fall through to initialize both timers. */
    case 2:
        path->remaining = duration;
        state->path.duration = duration;
    }
}
