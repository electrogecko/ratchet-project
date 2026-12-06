/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef short s16;
#define NULL 0

typedef struct {
    u8 pad[8];
    void (*fn)(void *);
    u8 pad2[0x14 - 0xC];
} CamVtbl;

extern CamVtbl D_003BC280[];

void cameraDispatchModeResetCallback_Metropolis(u8 *cam) {
    void (*fn)(void *) = D_003BC280[*(s16 *)(cam + 0x8C)].fn;
    if (fn != NULL) {
        fn(cam);
    }
}
