// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

extern unsigned char D_255D10[][32][64];
extern int D_248000[];

void func_00439670(int slot)
{
    register unsigned int flag __asm__("$2") = (unsigned int)D_255D10;
    unsigned int page = (unsigned int)slot * sizeof(D_255D10[0]);
    register int i __asm__("$3");
    unsigned int offset;
    int *indices;

    /* Keep the page displacement separate from the table address. */
    __asm__ ("" : : "r"(page));
    flag += page;
    /* Clear byte 0x1D in each of the 32 records, last to first. */
    flag += 31 * 64 + 0x1D;
    for (i = 31; i >= 0; --i) {
        *(unsigned char *)flag = 0;
        flag -= 64;
    }

    /* Invalidate the parallel index after clearing the last flag. */
    offset = (unsigned int)slot * sizeof(int);
    __asm__ ("" : "+r"(offset));
    indices = D_248000;
    *(int *)((unsigned char *)indices + offset) = -1;
}
