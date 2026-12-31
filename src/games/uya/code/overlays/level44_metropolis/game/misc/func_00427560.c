// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

extern int D_0024145C;

void func_00427560(int *variant, int *first, int *second, int *special)
{
    /* Variant zero preserves the incoming flag. Unknown variants leave all outputs intact. */
    switch (*variant) {
    case 0:
        *first = 0x325c66;
        *second = 0x4c6c74;
        break;
    case 1:
        *first = 0x325c66;
        *second = 0x4c6c74;
        *special = 0;
        break;
    case 2:
        *first = 0x325c66;
        *second = 0x4c6c74;
        *special = 1;
        break;
    case 3:
        if (D_0024145C == 41 || D_0024145C == 51 || D_0024145C == 48) {
            *first = 0xf0ebee;
            *second = 0xf0ebee;
        } else {
            *first = 0x5786ae;
            *second = 0x2e475c;
        }
        *special = 0;
        break;
    case 4:
        if (D_0024145C == 41 || D_0024145C == 51 || D_0024145C == 48) {
            *first = 0x312b2a;
            *second = 0x312b2a;
        } else {
            *first = 0x15212b;
            *second = 0x192834;
        }
        *special = 0;
        break;
    }
}
