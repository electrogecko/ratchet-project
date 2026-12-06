/* shelf-compile-profile: opt_stack_nosplit */
typedef unsigned char u8;
typedef struct {
    int f0;
    int f4;
    int f8;
    int fc;
    u8 pad10[4];
    u8 f14;
    u8 f15;
    u8 f16;
    u8 f17;
    u8 pad18[8];
    int f20;
    void* f24;
} AnimBehavior;
extern void* D_00245408;
void guiArenaFreeBlock_Metropolis(int, int);
void cppOperatorDeleteNoop_Metropolis(AnimBehavior*);
void guiAnimBehaviorDtor_Metropolis(AnimBehavior* a0, int a1) {
    a0->f24 = &D_00245408;
    if (a0->f20 != 0) {
        if (a0->f14 == 0) {
            guiArenaFreeBlock_Metropolis(a0->f20, a0->f0);
        }
        if (a0->f16 == 0) {
            guiArenaFreeBlock_Metropolis(a0->f20, a0->f8);
        }
        if (a0->f15 == 0) {
            guiArenaFreeBlock_Metropolis(a0->f20, a0->f4);
        }
        if (a0->f17 == 0) {
            guiArenaFreeBlock_Metropolis(a0->f20, a0->fc);
        }
    }
    if (a1 & 1) {
        cppOperatorDeleteNoop_Metropolis(a0);
    }
}
