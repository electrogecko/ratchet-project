// shelf-compile-profile: g8_opt_stack_ps2eeas

extern unsigned char D_24A040[][1120];

void func_00432DE8(unsigned char *input)
{
    register unsigned char *obj __asm__("$6") = input;
    register int index __asm__("$2") = *(int *)(obj + 148);
    int key = *(short *)(obj + 134);
    register unsigned char *state __asm__("$2") = D_24A040[index];

    /* Keep the selected camera record and the subrecord address distinct. */
    __asm__ ("" : "+r"(state));
    state += 336;
    __asm__ ("" : "+r"(state));
    if (*(int *)(state + 252) != key && *(int *)(state + 256) != 6) {
        obj[125] = 0;
        *(short *)(obj + 126) = 3;
    }
}
