// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DC5B4 D_001DC5B0

typedef unsigned char u8;
typedef struct { u8 bytes[1120]; } View;
extern View D_24A040[];
extern int D_002412A8;
extern int g_modeOverlayCurrentStreamState_Metropolis;
extern float D_001DC5B4, D_001DC5B0;

void func_00434770(u8 *camera)
{
    u8 *view = D_24A040[*(int *)(camera + 148)].bytes;
    u8 *player = view + 336;

    if (*(int *)(player + 252) != *(short *)(camera + 134) || D_002412A8 ||
        (g_modeOverlayCurrentStreamState_Metropolis && g_modeOverlayCurrentStreamState_Metropolis != -2)) {
        if (*(int *)(player + 252) != 4 && *(int *)(player + 252) != 81) {
            view[675] = 0;
            if (*(int *)(player + 260) == 28)
                *(short *)(camera + 126) = 3;
            else
                *(short *)(camera + 126) = 2;

            {
                u8 *v = D_24A040[*(int *)(camera + 148)].bytes;
                *(float *)(v + 712) = D_001DC5B4;
            }

            {
                u8 *v = D_24A040[*(int *)(camera + 148)].bytes;
                *(float *)(v + 696) = D_001DC5B0;
            }
        } else {
            *(int *)(view + 1112) = 2;
            *(short *)(camera + 126) = 1;
        }
    }
}
