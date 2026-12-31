// shelf-compile-profile: g32_opt_stack_noczd_ps2eeas_g32
// shelf-hoist-only: D_001D8268 D_001D826C

extern int D_001D8268;
extern unsigned char D_001D826C;
extern int *D_002412A0;
extern int D_34F2E0[], g_family2CurrentTick_Metropolis[];
extern char D_248C60[32];
extern const char D_243B00[], D_243B08[], D_243B18[];
extern void vaWidgetSetFrameContainerFlags_Metropolis(int frame, int flag, int value);
extern int uiGetMatchTimerHudHandle_Metropolis(int index);
extern int uiGetMenuHandleState_Metropolis(int handle);
extern int func_120048(char *dst, const char *format, ...);
extern void vaWidgetSetText_Metropolis(int widget, char *text);

void uiUpdateMatchTimerHud_Metropolis(void)
{
    if (D_001D8268) {
        /* Mode two reverses the two timer widget sets. */
        if (*D_002412A0 == 2) {
            vaWidgetSetFrameContainerFlags_Metropolis(0x40002, 1, 0);
            vaWidgetSetFrameContainerFlags_Metropolis(0x40001, 1, 0);
            vaWidgetSetFrameContainerFlags_Metropolis(0x40005, 1, 1);
            vaWidgetSetFrameContainerFlags_Metropolis(0x40006, 1, 1);
            vaWidgetSetFrameContainerFlags_Metropolis(0x40007, 1, 1);
            vaWidgetSetFrameContainerFlags_Metropolis(0x40008, 1, 1);
            vaWidgetSetFrameContainerFlags_Metropolis(0x40009, 1, 1);
            vaWidgetSetFrameContainerFlags_Metropolis(0x40003, 1, 1);
            vaWidgetSetFrameContainerFlags_Metropolis(0x40004, 1, 1);
        } else {
            vaWidgetSetFrameContainerFlags_Metropolis(0x40002, 1, 1);
            vaWidgetSetFrameContainerFlags_Metropolis(0x40001, 1, 1);
            vaWidgetSetFrameContainerFlags_Metropolis(0x40005, 1, 0);
            vaWidgetSetFrameContainerFlags_Metropolis(0x40006, 1, 0);
            vaWidgetSetFrameContainerFlags_Metropolis(0x40007, 1, 0);
            vaWidgetSetFrameContainerFlags_Metropolis(0x40008, 1, 0);
            vaWidgetSetFrameContainerFlags_Metropolis(0x40009, 1, 0);
            vaWidgetSetFrameContainerFlags_Metropolis(0x40003, 1, 0);
            vaWidgetSetFrameContainerFlags_Metropolis(0x40004, 1, 0);
        }
        D_001D8268--;
    } else {
        vaWidgetSetFrameContainerFlags_Metropolis(0x40000, 1, 0);
        {
            register int hidden __asm__("$3") = 1;
            __asm__ ("" : "+r"(hidden));
            D_001D826C = hidden;
        }
    }

    if (!D_001D826C && uiGetMenuHandleState_Metropolis(uiGetMatchTimerHudHandle_Metropolis(0)) == 1) {
        int remaining = D_34F2E0[0] - (g_family2CurrentTick_Metropolis[0] - D_34F2E0[1]);
        int minutes, seconds;

        if (remaining < 0)
            remaining = 0;
        minutes = remaining / 60000;
        seconds = remaining % 60000 / 1000;

        func_120048(D_248C60, D_243B08,
            minutes < 10 ? D_243B18 : D_243B00, minutes,
            seconds < 10 ? D_243B18 : D_243B00, seconds);
        vaWidgetSetText_Metropolis(0x4000B, D_248C60);
    }
}
