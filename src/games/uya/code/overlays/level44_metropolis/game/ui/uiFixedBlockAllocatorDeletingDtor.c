/* shelf-compile-profile: shared */
typedef unsigned char u8;
typedef int s32;

extern u8 D_1DA6E8;
extern void cppOperatorDeleteNoop_Metropolis(void *);

void uiFixedBlockAllocatorDeletingDtor_Metropolis(u8 *p, s32 flags) {
    *(void **)p = &D_1DA6E8;
    if (flags & 1) {
        cppOperatorDeleteNoop_Metropolis(p);
    }
}
