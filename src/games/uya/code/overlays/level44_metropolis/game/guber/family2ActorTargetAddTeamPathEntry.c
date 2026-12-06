/* shelf-compile-profile: g8_opt_stack */

struct TeamPathEntry {
    int f00;
    int actor;
    int f08;
};

extern struct TeamPathEntry D_0033FB30[30];

extern void family2ActorTargetEnsureSearchTableInit_Metropolis(int, int);

void family2ActorTargetAddTeamPathEntry_Metropolis(int actor, int val) {
    int i;
    family2ActorTargetEnsureSearchTableInit_Metropolis(actor, val);
    for (i = 0; i < 30; i++) {
        if (D_0033FB30[i].actor == actor) {
            return;
        }
        if (D_0033FB30[i].f00 == -1 && D_0033FB30[i].actor == -1) {
            break;
        }
    }
    if (i != 30) {
        D_0033FB30[i].actor = actor;
        D_0033FB30[i].f08 = val;
    }
}
