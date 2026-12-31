// shelf-compile-profile: g8_opt_stack_ps2eeas

typedef struct {
    char pad[44];
    short state;
    short unused;
    int size;
    int words;
} Transfer;

extern Transfer D_002257E0;

void func_00487B48(int input, long raw)
{
    register int value __asm__("$7") = input;
    unsigned char *entry = (unsigned char *)(int)raw;

    /* The callback argument carries an EE address in its low word. */
    if (!entry)
        return;
    *(int *)(entry + 24) = value;
    if (*(short *)(entry + 16) && D_002257E0.state == 1 && value) {
        D_002257E0.state = 2;
        D_002257E0.size = *(int *)(entry + 24);
        D_002257E0.words = *(int *)(entry + 24) / 4;
    }
}
