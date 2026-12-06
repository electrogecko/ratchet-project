/* shelf-compile-profile: os_g8_opt_stack */

extern int D_001D5C90;
int func_133100(void);
int func_1393E8(int, int, int, int);
extern int D_1A5990[4];
extern int D_241520[4];
void renderSelectDisplayBackend_Metropolis(void) {
    int temp_v1;
    func_133100();
    temp_v1 = D_1A5990[0];
    if (temp_v1 != 0) {
        D_001D5C90 = 0;
    }
    if (D_241520[0] != 0) {
        func_1393E8(0, 0, 0x50, 1);
        return;
    }
    func_1393E8(0, 1, (temp_v1 != 0) ? 3 : 2, 0);
}
