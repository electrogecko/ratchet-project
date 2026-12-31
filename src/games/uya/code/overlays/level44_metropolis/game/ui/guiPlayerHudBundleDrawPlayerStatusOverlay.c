// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D9FC4 D_001D9FC8 D_001D9FCC D_001D9FD0 D_001D9FD4 D_001D9FD8

extern int *D_002412A0;
extern int D_002483C0;
extern float D_001D9FC4, D_001D9FC8, D_001D9FCC, D_001D9FD0;
extern int D_001D9FD4;
extern unsigned int D_001D9FD8;
extern float vaFastCosf_Metropolis(float angle);
extern float vaFastSinf_Metropolis(float angle);
extern void func_004CB5A0(void *map, int group, unsigned int icon, int x, int y, int flag);

void guiPlayerHudBundleDrawPlayerStatusOverlay_Metropolis(void *map, int group, int x, int y, int flag)
{
    unsigned int i;
    float pi;
    float sx, sy, dx, dy;

    if (!D_002483C0)
        return;
    sx = D_001D9FC4;
    sy = D_001D9FC8;
    dx = D_001D9FCC;
    dy = D_001D9FD0;
    if (*D_002412A0 > 1) {
        if (*D_002412A0 > 2) {
            sx = sy = 0.65f;
            dx = 60.0f;
            dy = 17.5f;
        } else {
            sx = sy = 0.727f;
            dx = 110.0f;
            dy = -2.0f;
        }
    }

    /* The divisor controls spacing. Retail always draws eight entries. */
    pi = 3.14159265f;

    for (i = 0; i < 8; i++) {
        float angle = 2.0f * i * pi / D_002483C0 - pi + 1.57079633f;
        int px = x + dx + (int)(vaFastCosf_Metropolis(angle) * 74.0f * sx);
        int py = y + dy + (int)(vaFastSinf_Metropolis(angle) * 74.0f * sy);
        if (i == D_001D9FD8)
            func_004CB5A0(map, group, i, px, py + D_001D9FD4, flag);
        else
            func_004CB5A0(map, group, i, px, py, flag);
    }
}
