// shelf-compile-profile: g8_opt_stack_gifpages_eeas_loop6_g8
// shelf-hoist-only: D_001DC7EC D_001D6E20 D_001D6E28 D_001D6E30

typedef struct { // 0x08
    /* 0x00 */ char pad[4];
    /* 0x04 */ unsigned short age;
    /* 0x06 */ short tail;
} Entry;

typedef struct { // 0x48
    /* 0x00 */ char pad[36];
    /* 0x24 */ int count;
    /* 0x28 */ char gap[28];
    /* 0x44 */ int other;
} Page;

extern int D_00249150, D_00240474, D_00248074, D_00248080, D_00240470;
extern int D_001DC7EC, D_001D6E30;
extern long D_001D6E20, D_001D6E28;
extern long D_0025A080[][2];
extern Page *D_00248378;
extern Entry *D_00248384, *D_00248388;
extern int D_001FC5D0[];
extern void fontInvalidateGsTextureCache_Metropolis(void);

void vaSetupGifPaging_Metropolis(int skip)
{
    int i;
    int old = D_00249150;

    D_00248074 = old;
    __asm__ ("" : "+r"(old) : "m"(D_00248074));
    D_00249150 = old + 16;
    D_00240470 = D_00240474;
    D_001DC7EC = 0;

    if (D_00248080 > 0) {
        long *ptr = D_0025A080[0];
        i = D_00248080;
        do {
            *ptr = 0;
            ptr += 2;
        } while (--i);
    }
    D_001D6E20 = 0;
    D_001D6E28 = 0;
    D_001D6E30 = 0;

    if (!skip) {
        int i;
        Page *page = D_00248378;

        /* Check the age limit only on the first list. Both loops reread
         * the page descriptor after processing each entry. */
        for (i = 0; i < page->other; i++) {
            __asm__ ("" : "+r"(i));
            if (D_00248384[i].age >= (D_001FC5D0[1] >> 8))
                D_00248384[i].age = 0;
            __asm__ ("" : "=m"(D_00248378));
            page = D_00248378;
        }

        __asm__ ("" : "+r"(page));
        for (i = 0; i < page->count; i++) {
            __asm__ ("" : "+r"(i));
            D_00248388[i].age = 0;
            __asm__ ("" : "=m"(D_00248378));
            page = D_00248378;
        }
    }

    fontInvalidateGsTextureCache_Metropolis();
}
