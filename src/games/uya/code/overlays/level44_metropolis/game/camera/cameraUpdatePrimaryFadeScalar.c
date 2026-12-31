// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

typedef struct {
    unsigned char reserved[0xC8];
    float primaryRate;
    float primaryTarget;
    int primaryTimer;
    float secondaryRate;
    float returnRate;
    float secondaryTarget;
    int secondaryTimer;
} CameraFadeState;

extern unsigned char D_24A040[];
extern float D_248050[2];
extern float dampFloatTowardTarget_Metropolis(float *value, float target, float rate);
extern int vaFastDecTimeInt_Metropolis(int *timer);

void cameraUpdatePrimaryFadeScalar_Metropolis(int player)
{
    CameraFadeState *cam = (CameraFadeState *)(D_24A040 + player * 0x460 + 0x60);

    if (cam->primaryRate != 0.0f) {
        dampFloatTowardTarget_Metropolis(&D_248050[player], cam->primaryTarget, cam->primaryRate);

        if (D_248050[player] == cam->primaryTarget) {
            if (vaFastDecTimeInt_Metropolis(&cam->primaryTimer) == 1)
                cam->primaryTarget = 0.0f;
        }
        if (cam->primaryTarget <= 0.0f && D_248050[player] <= 0.0f)
            cam->primaryRate = 0.0f;
    }
}
