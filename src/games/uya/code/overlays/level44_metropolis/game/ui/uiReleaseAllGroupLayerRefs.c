/* shelf-compile-profile: g8_opt_stack */
typedef unsigned char u8;

struct Group {
    u8 pad0[0x50];
    void *slots[35];
    u8 padDC[0x41DC - 0xDC];
};

extern struct Group D_2E1CA0[];
extern struct Group D_2F65EC[];
extern void uiReleaseRefCountedObject_Metropolis(void *);

void uiReleaseAllGroupLayerRefs_Metropolis(void) {
    if (D_2E1CA0 != 0) {
        struct Group *g = D_2F65EC;
        while (g != D_2E1CA0) {
            g--;
            if (g->slots != 0) {
                void **p = &g->slots[35];
                while (g->slots != p) {
                    p--;
                    if (*p != 0) {
                        uiReleaseRefCountedObject_Metropolis(*p);
                    }
                    *p = 0;
                }
            }
        }
    }
}
