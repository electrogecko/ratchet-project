/* shelf-compile-profile: g8_opt_stack_nosplit */

typedef struct {
    char pad0[0x1C4];
    int unk1C4;
} Pad;

extern int D_001D853C;
extern int D_001D8538;
extern Pad *D_001D5A54;
extern int D_001D8554;
extern int D_001D8540;
extern int D_001D8558;
extern Pad *D_002412E4[];

void frameNoopCallback_Metropolis(void);
void soundPlayGlobalDefinition_Metropolis(int, int, int);

int uiPollPauseMenuReturnGate_Metropolis(void) {
    if (D_001D853C == 1) {
        return 0;
    }
    frameNoopCallback_Metropolis();
    switch (D_001D8538) {
        case 0:
            if (D_001D5A54->unk1C4 & D_001D8554) {
                D_001D8540 = 1;
                D_001D853C = 1;
                soundPlayGlobalDefinition_Metropolis(4, 0, 0);
            } else if (D_001D5A54->unk1C4 & D_001D8558) {
                D_001D853C = 1;
                D_001D8540 = 2;
                soundPlayGlobalDefinition_Metropolis(4, 0, 0);
            }
            break;
        case 1:
            if (D_002412E4[0]->unk1C4 & D_001D8554) {
                D_001D8540 = 1;
                soundPlayGlobalDefinition_Metropolis(0x12, 0, 0);
                D_001D853C = 1;
            }
            break;
    }
    return 1;
}
