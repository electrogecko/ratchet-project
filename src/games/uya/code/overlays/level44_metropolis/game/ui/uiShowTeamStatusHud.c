/* shelf-compile-profile: g8_opt_stack_nosplit */

extern unsigned char D_001D7EDC;
extern int *D_002412A0[];
extern int D_001D7ED8;
extern float D_00248928[];
extern float D_0024892C[];
extern float D_00248930[];
extern float D_00248934[];

void uiSelectActiveGroup_Metropolis(int);
void vaWidgetSetFrameContainerFlags_Metropolis(int, int, int);

void uiShowTeamStatusHud_Metropolis(int a0, float *a1, float *a2) {
    if (D_001D7EDC != 0) {
        uiSelectActiveGroup_Metropolis((*D_002412A0[0] < 2) ? 0 : 4);
        D_001D7ED8 = a0;
        D_00248928[0] = a1[0];
        D_0024892C[0] = a1[1];
        D_00248930[0] = a2[0];
        D_00248934[0] = a2[1];
        vaWidgetSetFrameContainerFlags_Metropolis(0x70000, 1, 1);
    }
}
