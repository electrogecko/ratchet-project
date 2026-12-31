// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DC57C

extern unsigned char D_24A040[][1120];
extern float D_001DC57C;

typedef struct {
    int active;
    int reset;
    float limit;
    float time;
} CameraTimer;

void func_00432C80(int slot)
{
    unsigned char *record = D_24A040[slot];
    CameraTimer *timer;

    timer = (CameraTimer *)(record + 1008);
    timer->limit = 10000.0f;
    if (!timer->reset) {
        timer->time -= D_001DC57C;
        if (timer->time < 0.0f)
            timer->time = 0.0f;
    } else {
        timer->reset = 0;
    }
    timer->active = 0;
}
