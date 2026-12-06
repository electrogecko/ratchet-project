/* shelf-compile-profile: g8_opt_stack */
typedef unsigned char u8;
typedef unsigned int u32;

struct TexPair {
    short t0;
    short t1;
};

struct SubMesh {
    u8 indices[12];
    int matBase;
};

struct MobyClass {
    u8 pad0[0x20];
    struct SubMesh *sub;
};

extern int D_2716B0[];
extern struct MobyClass *D_26DE00[];
extern struct TexPair D_270EF0[];

void mobyRenderPatchClassMaterialRegs_Metropolis(void) {
    int *p = D_2716B0;
    while (*p >= 0) {
        struct SubMesh *sm = D_26DE00[*p]->sub;
        while (1) {
            u8 *m = (u8 *)(sm->matBase & 0x7FFFFFFF);
            u8 *idx = sm->indices;
            while (*idx != 0xFF) {
                struct TexPair *tp = &D_270EF0[*idx];
                if (tp->t0 != 0) {
                    *(u32 *)(m + 0x30) = (*(u32 *)(m + 0x30) & 0xFFFFC000) | tp->t0;
                }
                if (tp->t1 != 0) {
                    *(u32 *)(m + 0x40) = (*(u32 *)(m + 0x40) & 0xFFFFC000) | tp->t1;
                }
                idx++;
                m += 0x40;
            }
            if (sm->matBase < 0) {
                break;
            }
            sm++;
        }
        p++;
    }
}
