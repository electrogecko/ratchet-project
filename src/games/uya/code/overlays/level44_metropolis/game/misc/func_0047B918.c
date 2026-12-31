// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8

typedef unsigned char u8;
extern u8 *D_002485DC;
void func_0047B918(u8 *object, short *list)
{
    int i;

    /* The count occupies slot zero. Replace the match with the last index. */
    for (i = 1; i <= list[0]; i++) {
        if (D_002485DC + list[i] * 256 == object) {
            list[i] = list[list[0]];
            list[0]--;
            return;
        }
    }
}
