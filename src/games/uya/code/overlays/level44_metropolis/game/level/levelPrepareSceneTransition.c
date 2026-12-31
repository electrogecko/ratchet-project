#include "metropolis_quadword.h"

typedef struct {
    int reserved[36];
    int handles[6];
} Slots;

extern int D_25B840[], D_25BA00[];
extern unsigned char D_2257E0[];
extern Slots D_1FE1A0;

extern int D_002481EC, D_002481C0;
extern void memFill32_Metropolis(void *dst, int fill, int count);
extern int vaModeRequestChange_Metropolis(int mode, int push, int arg, int flags, unsigned char *done);
extern void vaModeApplyPendingChange_Metropolis(void);
extern void func_1264E0(int value);
extern void func_194CB8(int a, int b, int c, int d, int e);
extern void func_194760(void);
extern int func_193680(void);
extern void soundResetRuntimeState_Metropolis(void);
extern void vaStopTrackFunc_Metropolis(void);
extern void func_193C70(int value);
extern void func_193C40(void);

typedef struct {
    int pad[8];
    short type, index;
    int extra[2];
    short flags, mode;
    int gap[13];
    int request;
} State;
typedef struct {
    short previous, next;
    int group, a, b;
} Rule;
typedef void (*Callback)(void);
typedef void (*Start)(int a, int b);
typedef struct {
    volatile int mode;
    Start init;
    Callback step, update, draw, finish;
} Profile;
typedef struct {
    char pad[0x228];
    float nearZ, farZ;
    int pad230[2];
    float scale, bias;
    int pad240[4];
    int x, y, z;
} Projection;

extern State D_1FC4C0;
extern Rule D_3B9A28[];
extern Profile D_3B99E0[];
extern Projection D_259980;
extern int D_0024145C, D_00244000, D_00240408;
extern int D_0024040C;
extern int D_001DA138, D_001DA13C, D_001DA118, D_001DA11C;
extern Start D_001DA104;
extern Callback D_001DA108, D_001DA10C, D_001DA110, D_001DA114;
extern unsigned char D_002480E4, D_002480E5, D_002480E6;
extern float D_002480E8, D_002480EC, D_002480F0, D_002480F4;
extern float D_24A210[4];
extern char D_2657C0[];
extern void levelRenderLoadingSceneFrame_Metropolis(void);
extern void renderSetScreenClearRgb_Metropolis(int r, int g, int b);
extern void func_195048(int scene, void *data);
extern void func_195AE8(void);
extern int levelSelectDefaultTransitionCase_Metropolis(void);
extern void func_004CFEE8(void);

int levelPrepareSceneTransition_Metropolis(void)
{
    int previous, next, group, i;
    Rule *rule;
    Profile *profile;

    memFill32_Metropolis(D_25B840, -1, 128);
    vaModeRequestChange_Metropolis(6, 2, 0, 0, 0);
    vaModeApplyPendingChange_Metropolis();
    D_25BA00[4] |= 0x80000000;
    func_1264E0(0);
    func_194CB8(2, 0, 0, 0, 0);
    func_194760();
    func_193680();
    soundResetRuntimeState_Metropolis();
    vaStopTrackFunc_Metropolis();

    D_2257E0[7] = 1;
    for (i = 0; i < 6; i++) {
        if (D_1FE1A0.handles[i]) {
            func_193C70(D_1FE1A0.handles[i]);
            func_193C40();
            D_002481EC = 0;
            D_1FE1A0.handles[i] = 0;
        }
    }

    D_1FC4C0.type = 2;
    D_1FC4C0.mode = -1;
    D_1FC4C0.index = -1;
    D_1FC4C0.flags = 0;
    D_1FC4C0.request = -1;
    D_00244000 = 0;
    previous = D_001DA138 = D_0024145C;
    next = D_001DA13C = D_002481C0;

    /* First matching rule wins. Either endpoint can be a wildcard. */
    i = 0;
    rule = D_3B9A28;
    do {
        if (rule->previous == -1 && rule->next == next)
            break;
        if (rule->previous == previous && (rule->next == -1 || rule->next == next))
            break;
        i++;
        rule++;
    } while (i < 17);

    group = 2;
    D_001DA11C = 0;
    D_001DA118 = 0;
    if (i < 17) {
        D_001DA11C = rule->b;
        D_001DA118 = rule->a;
        group = rule->group;
    }

    /* A missing draw callback keeps the standard loading frame. */
    D_001DA110 = levelRenderLoadingSceneFrame_Metropolis;
    D_001DA104 = 0;
    D_001DA108 = 0;
    D_001DA10C = 0;
    D_001DA114 = 0;
    profile = &D_3B99E0[group];
    if (profile->init) D_001DA104 = profile->init;
    if (profile->step) D_001DA108 = profile->step;
    if (profile->update) D_001DA10C = profile->update;
    if (profile->draw) D_001DA110 = profile->draw;
    if (profile->finish) D_001DA114 = profile->finish;
    D_1FC4C0.mode = profile->mode;

    D_259980.x = 0;
    D_259980.y = 0;
    D_259980.z = 16;
    D_259980.nearZ = 0.0f;
    D_259980.farZ = 524288.0f;
    D_259980.scale = 255.0f;
    D_259980.bias = 128.0f;
    D_002480E4 = D_259980.x;
    D_002480E5 = D_259980.y;
    D_002480E6 = D_259980.z;
    D_002480E8 = D_259980.nearZ;
    D_002480EC = D_259980.farZ;
    D_002480F0 = D_259980.scale;
    D_002480F4 = D_259980.bias;
    renderSetScreenClearRgb_Metropolis(0, 0, 0);

    D_25BA00[4] |= 0x80000000;
    clearQuadword(D_24A210);
    D_24A210[2] = -1.0f;
    D_0024145C = D_002481C0;
    D_00240408 = 0;
    D_0024040C = 0;
    func_195048(D_0024145C, D_2657C0);
    func_195AE8();
    levelSelectDefaultTransitionCase_Metropolis();
    func_004CFEE8();
    if (D_001DA104)
        D_001DA104(D_001DA118, D_001DA11C);
    return 1;
}
