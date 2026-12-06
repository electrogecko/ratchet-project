/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef short s16;
#define NULL 0

typedef struct {
    u8 pad[0x10];
    void (*fn)(void *);
} CamVtbl;

extern CamVtbl D_003BC280[];

void cameraDispatchModeUpdateCallback_Metropolis(u8 *cam) {
    void (*fn)(void *) = D_003BC280[*(s16 *)(cam + 0x8C)].fn;
    if (fn != NULL) {
        fn(cam);
    }
}
