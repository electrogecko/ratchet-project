typedef struct {
    unsigned char pad[348];
    int state;
    int unused;
    int request;
} Transition;

extern Transition D_1A4560;

typedef struct {
    int reserved[36];
    int handles[6];
} Slots;

extern unsigned char D_2257E0[];
extern Slots D_1FE1A0;

typedef struct {
    char pad[0x228];
    float nearZ, farZ;
    int pad230[2];
    float scale, bias;
    int pad240[4];
    int x, y, z;
} Projection;

extern Projection D_259980;
extern int D_0024145C, D_00240408, D_002481C0, D_002481EC;
extern int levelRunSceneTransition_Metropolis(void);
extern void renderStepBlackFadeFrames_Metropolis(int frames);
extern unsigned char D_002480E4, D_002480E5, D_002480E6;
extern float D_002480E8, D_002480EC, D_002480F0, D_002480F4;

extern char D_2657C0[];

extern void renderSetScreenClearRgb_Metropolis(int r, int g, int b);
extern void func_195048(int scene, void *data);

extern void func_194CB8(int a, int b, int c, int d, int e);
extern void func_194760(void);

extern void soundResetRuntimeState_Metropolis(void);
extern void vaStopTrackFunc_Metropolis(void);
extern void func_1264E0(int value);
extern void func_139E08(int value);
extern void func_195AE8(void);
extern void uiMenuUpdateTransitionState_Metropolis(void);
extern void modeOverlayDispatchCurrentState_Metropolis(void);
extern int levelLoadAdvanceStagedBootstrap_Metropolis(void);
extern void func_193C70(int value);
extern int func_193680(void);
extern void func_193C40(void);
extern void func_194C78(void *callback);
extern int func_194B28(int value);
extern void gfxRemoveDmaInterruptHandlers_Metropolis(void);

void levelRunBlockingReload_Metropolis(void)
{
    int i;

    if (levelRunSceneTransition_Metropolis())
        return;

    /* Scene 39 skips the six-frame fade. The next scene is read again
       after the fade and can change during those frames. */
    if (D_002481C0 != 39)
        renderStepBlackFadeFrames_Metropolis(6);
    D_00240408 = 0;
    D_0024145C = D_002481C0;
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

    func_195048(D_0024145C, D_2657C0);
    D_2257E0[7] = 1;
    do {
        func_1264E0(0);
        func_139E08(0);
        uiMenuUpdateTransitionState_Metropolis();
        modeOverlayDispatchCurrentState_Metropolis();
        func_195AE8();
    } while (!levelLoadAdvanceStagedBootstrap_Metropolis());
    while (D_1A4560.state != 2 || D_1A4560.request >= 0) {
        func_1264E0(0);
        func_139E08(0);
        uiMenuUpdateTransitionState_Metropolis();
        modeOverlayDispatchCurrentState_Metropolis();
        func_195AE8();
    }

    /* Unlike the transition finalizer this wait does not pump updates. */
    while (func_193680())
        ;
    func_193C40();
    func_194C78(0);
    func_194B28(0);
    func_194B28(0);
    D_2257E0[7] = 0;
    gfxRemoveDmaInterruptHandlers_Metropolis();
}
