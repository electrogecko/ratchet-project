/* shelf-compile-profile: g8_opt_stack */
typedef unsigned char u8;
struct Entry337360 {
    int unk00;
    u8 pad04[0x1C - 4];
    int unk1C;
    u8 pad20[0x31 - 0x20];
    u8 unk31;
    u8 pad32[0x44 - 0x32];
};
extern struct Entry337360 g_family2ObjectTable_Metropolis[50];
int func_003E1200(int target) {
    struct Entry337360 *p = g_family2ObjectTable_Metropolis;
    struct Entry337360 *end = &g_family2ObjectTable_Metropolis[50];
    do {
        if (p->unk31 == 1 && p->unk1C == target) {
            return p->unk00;
        }
        p++;
    } while ((int)p < (int)end);
    return -1;
}
