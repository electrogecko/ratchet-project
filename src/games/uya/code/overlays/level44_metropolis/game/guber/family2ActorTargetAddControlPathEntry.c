/* shelf-compile-profile: g8_opt_stack */

struct TeamPathEntry {
    int f00;
    int f04;
    int f08;
};

extern struct TeamPathEntry D_0033FB30[30];

extern void family2ActorTargetEnsureSearchTableInit_Metropolis(int, int);

void family2ActorTargetAddControlPathEntry_Metropolis(int f00, int val) {
    int i;
    family2ActorTargetEnsureSearchTableInit_Metropolis(f00, val);
    for (i = 0; i < 30; i++) {
        if (D_0033FB30[i].f08 == val) {
            return;
        }
        if (D_0033FB30[i].f00 == -1 && D_0033FB30[i].f04 == -1) {
            break;
        }
    }
    if (i != 30) {
        D_0033FB30[i].f00 = f00;
        D_0033FB30[i].f08 = val;
    }
}
