/* shelf-compile-profile: g8_opt_stack_nosplit */
extern int D_002485DC[];
void func_0047B8A0(int moby, short *list, short maxCount) {
    int idx = (short)((moby - D_002485DC[0]) >> 8);
    int i;
    for (i = 1; i <= list[0]; i++) {
        if (list[i] == idx) return;
    }
    if (list[0] < maxCount) {
        list[0]++;
        list[list[0]] = idx;
    }
}
