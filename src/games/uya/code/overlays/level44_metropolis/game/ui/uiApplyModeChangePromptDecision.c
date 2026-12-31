typedef struct { char pad[420]; int pressed; } Input;

extern Input *D_002412E4;
extern int D_00240578, D_0024057C, D_001D8294;
extern unsigned char D_00242B2C, D_00242B2D, D_002484F0;
extern int D_001A4560[];
extern void vaModePopStackedChange_Metropolis(int, int);
extern void modeOverlayRequestDirtyPrompt_Metropolis(int, int);
extern void modeOverlayNoopAcceptHook_Metropolis(void);
extern void modeRequestGameplayReload_Metropolis(void);

#define BUTTONS (D_002412E4->pressed)
#define FLAGS D_0024057C

void uiApplyModeChangePromptDecision_Metropolis(void)
{
    switch (D_00240578) {
    case 3:
        if (BUTTONS & 64) {
            FLAGS &= ~1;
            D_001D8294++;
        }
        break;

    case 8:
        if (BUTTONS & 32) {
            FLAGS |= 8;
        } else if (BUTTONS & 16) {
            if (D_00242B2D) {
                modeRequestGameplayReload_Metropolis();
            } else {
                FLAGS |= 32;
                FLAGS &= ~2;
                FLAGS &= ~4;
                if (!D_00242B2C)
                    vaModePopStackedChange_Metropolis(6, 0);
            }
        }
        break;

    case 15:
        if (BUTTONS & 32) {
            modeOverlayRequestDirtyPrompt_Metropolis(0, 0);
        } else if (BUTTONS & 16) {
            if (D_00242B2D) {
                modeRequestGameplayReload_Metropolis();
            } else {
                FLAGS |= 32;
                FLAGS &= ~2;
                FLAGS &= ~4;
                if (!D_00242B2C)
                    D_001D8294++;
            }
        }
        break;

    case 22:
        if (BUTTONS & 64) {
            FLAGS &= ~64;
            FLAGS &= ~1024;
            FLAGS &= ~2;
            FLAGS &= ~4;
            /* The retail path reads this flag even though both
             * choices advance the same counter. */
            if (D_00242B2C) {
                D_001D8294++;
            } else {
                D_001D8294++;
            }
        }
        break;

    case 19:
    case 20:
    case 24:
        if (D_001A4560[2] == 2) {
            if (D_001A4560[4] == 0)
                D_00240578 = 11;
            else if (D_001A4560[4] == -1) {
                D_001A4560[4] = 0;
                D_00240578 = 11;
            } else if (D_001A4560[4] == -2)
                D_00240578 = 7;
            else
                D_00240578 = 14;
            D_001D8294++;
        } else {
            modeRequestGameplayReload_Metropolis();
        }
        break;

    case 14:
        if (!D_002484F0)
            break;

    case 4:
    case 5:
    case 7:
        if (BUTTONS & 64) {
            FLAGS &= ~2;
            FLAGS &= ~4;
            D_001D8294++;
        }
        break;

    case 21:
        if (D_00242B2C && !D_002484F0) {
            if (BUTTONS & 64) {
                modeOverlayNoopAcceptHook_Metropolis();
                FLAGS &= ~2;
                FLAGS &= ~4;
                FLAGS |= 32;
                modeRequestGameplayReload_Metropolis();
            }
        } else if (D_00242B2D) {
            if (BUTTONS & 64)
                modeRequestGameplayReload_Metropolis();
        } else if (BUTTONS & 64) {
            FLAGS &= ~2;
            FLAGS &= ~4;
            D_001D8294++;
        }
        break;

    case 26:
    case 27:
        if (BUTTONS & 64) {
            modeOverlayNoopAcceptHook_Metropolis();
            FLAGS &= ~2;
            FLAGS &= ~4;
            FLAGS |= 32;
            modeRequestGameplayReload_Metropolis();
        } else if (BUTTONS & 16) {
            FLAGS |= 32;
            D_001D8294++;
        }
        break;

    case 6:
        if (D_00242B2C && !D_002484F0) {
            if (BUTTONS & 64) {
                modeOverlayNoopAcceptHook_Metropolis();
                FLAGS &= ~2;
                FLAGS &= ~4;
                modeRequestGameplayReload_Metropolis();
            }
            if (BUTTONS & 16) {
                FLAGS |= 32;
                FLAGS &= ~2;
                FLAGS &= ~4;
                D_001D8294++;
            }
        } else if (!D_00242B2C && D_00242B2D) {
            if (BUTTONS & 32)
                modeRequestGameplayReload_Metropolis();
        } else if (BUTTONS & 64) {
            FLAGS |= 32;
            FLAGS &= ~2;
            FLAGS &= ~4;
            D_001D8294++;
        }
        break;

    case 1:
    case 11:
    case 18:
        if (!(FLAGS & 6))
            D_001D8294++;
        break;

    case 32:
        break;
    }
}
