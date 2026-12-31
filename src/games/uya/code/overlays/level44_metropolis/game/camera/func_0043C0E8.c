// shelf-compile-profile: g8_opt_stack_fpu2_ps2eeas_g8

extern unsigned char D_24A040[][1120];
extern float D_248050[2];

void func_0043C0E8(int slot, float duration)
{
    unsigned char *state;
    float speed;
    float *target;

    state = D_24A040[slot];
    target = D_248050 + slot;
    speed = 1.0f / duration;
    *target = 1.0f;
    *(float *)(state + 300) = 0.0f;
    *(float *)(state + 296) = speed;
}
