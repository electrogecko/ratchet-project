// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned char u8;
typedef struct { u8 bytes[1120]; } View;
extern View D_24A0A0[];
extern float vecDot3_Metropolis(float *, float *);
extern void cameraRequestDistanceSpring_Metropolis(int, int, float, float);

void cameraUpdateForwardDistanceBoost_Metropolis(u8 *camera, float *rate, float *limit)
{
    register float *outRate __asm__("$19") = rate;
    register float *outLimit __asm__("$20") = limit;
    u8 *view = D_24A0A0[*(int *)(camera + 148)].bytes;
    u8 *player = D_24A0A0[*(int *)(camera + 148)].bytes + 240;
    u8 *p = *(u8 **)(camera + 112);
    u8 *b = p + 608;
    u8 *spring = p + 384;

    if (!*(short *)(b + 6) &&
        ((*(short *)(b + 4) && *(float *)(view + 164) == 0.f &&
          vecDot3_Metropolis((float *)(*(u8 **)(player + 240) + 192), (float *)camera) <= -.3f) ||
         (__builtin_fabsf(*(float *)(view + 164)) > .0001f &&
          vecDot3_Metropolis((float *)(view + 128), (float *)camera) <= -.3f))) {
        float scale, dist;

        *(short *)(b + 4) = 120;
        scale = *(float *)(view + 164) * 14.2857f;
        if (scale > 1.f)
            scale = 1.f;

        dist = *(float *)(spring + 88) + (*(float *)(b + 12) - *(float *)(spring + 88)) * scale;
        if (*(float *)(b + 8) < dist)
            *(float *)(b + 8) = dist;

        cameraRequestDistanceSpring_Metropolis(*(int *)(camera + 148), 0, *(float *)(b + 8), .003f);
        *outRate = scale * (.04f - .02f) + .02f;
        *outLimit = scale * (.3f - .2f) + .2f;
    } else {
        if (*(short *)(b + 4)) {
            *(short *)(b + 4) = 0;
            *(float *)(b + 8) = *(float *)(spring + 88);
        }
        {
            register float inactive __asm__("$f0") = *(int *)(player + 256) == 134 ? .04f : .02f;
            *outRate = inactive;
            *outLimit = .2f;
        }
    }
}
