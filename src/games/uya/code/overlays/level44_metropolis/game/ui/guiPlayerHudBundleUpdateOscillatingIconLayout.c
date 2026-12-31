// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D9F60 D_001D9F64 D_001D9F68 D_001D9F6C D_001D9F70 D_001D9F74 D_001D9F78 D_001D9F7C D_001D9F80 D_001D9F84 D_001D9F88 D_001D9F8C D_001D9F90 D_001D9F94 D_001D9F98 D_001D9F9C

extern int *D_002412A0;
extern float D_001D9F60;
extern int D_001D9F64, D_001D9F68;
extern float D_001D9F6C, D_001D9F70, D_001D9F74;
extern int D_001D9F78, D_001D9F7C;
extern int D_001D9F80, D_001D9F84;
extern float D_001D9F88, D_001D9F8C, D_001D9F90;
extern int D_001D9F94, D_001D9F98;
extern unsigned int D_001D9F9C;
extern float angleAddWrapPi_Metropolis(float a, float b);
extern float vaFastCosf_Metropolis(float x);
extern float vaFastSinf_Metropolis(float x);
extern void guiBehaviorSetPositionVector_Metropolis(void *obj, float x, float y, float z, float w);
extern void guiBehaviorSetScaleVector_Metropolis(void *obj, float x, float y, float z, float w);
extern int guiBehaviorGetColorPtr_Metropolis(char *obj);

void guiPlayerHudBundleUpdateOscillatingIconLayout_Metropolis(char *hud)
{
    int i;
    register unsigned int *color __asm__("$2");

    for (i = 0; i < 8; i++) {
        int x, y, dx, dy;
        float radius, sx, sy;
        float angle, px, py;
        char *icon;

        /* Large split layouts update the shared icon size. */
        if (*D_002412A0 > 2) {
            D_001D9F60 = 18.0f;
            x = D_001D9F64;
            y = D_001D9F68;
            radius = D_001D9F6C;
            sx = D_001D9F70;
            sy = D_001D9F74;
            dx = D_001D9F78;
            dy = D_001D9F7C;
        } else {
            x = D_001D9F80;
            y = D_001D9F84;
            radius = D_001D9F88;
            sx = D_001D9F8C;
            sy = D_001D9F90;
            dx = D_001D9F94;
            dy = D_001D9F98;
        }
        angle = angleAddWrapPi_Metropolis(2.0f * i * 3.14159265f * 0.125f - 3.14159265f, 1.57079633f);
        px = dx + x + (int)(radius * vaFastCosf_Metropolis(angle) * sx);
        py = dy + y + (int)(radius * vaFastSinf_Metropolis(angle) * sy);
        icon = hud + 1636 + 48 * i;
        guiBehaviorSetPositionVector_Metropolis(icon, px, py, 0.0f, 0.0f);
        guiBehaviorSetScaleVector_Metropolis(icon, D_001D9F60, D_001D9F60, 0.0f, 0.0f);
        color = (unsigned int *)guiBehaviorGetColorPtr_Metropolis(icon);
        *color = (*color & 0xff000000) | (D_001D9F9C & 0xffffff);
    }

    /* Retain both icon alpha bytes. */
    color = (unsigned int *)guiBehaviorGetColorPtr_Metropolis(hud + 1480);
    *color = (*color & 0xff000000) | 0x6ec8ff;
    color = (unsigned int *)guiBehaviorGetColorPtr_Metropolis(hud + 1528);
    *color = (*color & 0xff000000) | 0x6ec8ff;
}
