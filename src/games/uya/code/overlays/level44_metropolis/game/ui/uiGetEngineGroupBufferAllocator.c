// shelf-compile-profile: g64_opt_stack_eeas_loop6_g64
// shelf-hoist-only: D_1DDB00 D_001DDB38

typedef struct { // 0x1C
    /* 0x00 */ int data[7];
} Allocator;

extern Allocator D_1DDB00[2];
extern int D_001DDB38;
extern void uiFixedBlockAllocatorConstruct_Metropolis(Allocator *);
extern char func_004D42A8[];
extern void func_118ED0(void (*)(void));

Allocator *uiGetEngineGroupBufferAllocator_Metropolis(int index)
{
    if (!D_001DDB38) {
        Allocator *p = D_1DDB00;
        int i = 1;
        do {
            uiFixedBlockAllocatorConstruct_Metropolis(p);
            ++p;
        } while (--i != -1);
        D_001DDB38 = 1;
        func_118ED0((void (*)(void))(func_004D42A8 + 0x38));
    }
    return D_1DDB00 + index;
}
