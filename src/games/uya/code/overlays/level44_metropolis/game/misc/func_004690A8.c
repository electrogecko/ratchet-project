/* shelf-compile-profile: g8_opt_stack */

struct Item90A8 { int a; int b; };
struct S90A8 { unsigned char pad[0x24DE0]; struct Item90A8 items[3]; };
extern struct S90A8 *D_001D7340;
void func_004690A8(unsigned int arg0) {
    if (arg0 < 3U) {
        D_001D7340->items[arg0].a = 0;
        D_001D7340->items[arg0].b = 0;
    }
}
