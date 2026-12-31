// shelf-compile-profile: g8_opt_stack_ps2eeas

typedef struct { int pad[131]; int *settings; } State;
extern State D_0034F2E0;
extern int D_0034F4D4[];

void func_0049C390(int *size, float *x, float *width, float *step, int *team0, int *team1)
{
    int i;

    *size = D_0034F4D4[0];
    switch (*size) {
    case 4:
        *x = -0.143999994f;
        *width = 0.0599999987f;
        *step = 0.071800001f;
        break;
    case 5:
        *x = -0.150999993f;
        *width = 0.0460000001f;
        *step = 0.057f;
        break;
    case 6:
        *x = -0.153999999f;
        *width = 0.0375999995f;
        *step = 0.0469999984f;
        break;
    default:
        *x = -0.158999994f;
        *width = 0.0299999993f;
        *step = 0.0410000011f;
        break;
    }

    *team0 = 0;
    *team1 = 0;
    for (i = 0; i < 8; i++) {
        int *settings = D_0034F2E0.settings;
        register int index __asm__("$3") = i * 4;
        int team = *(int *)((unsigned char *)settings + index + 168);

        if (team == 0)
            ++*team0;
        else if (team == 1)
            ++*team1;
    }
}
