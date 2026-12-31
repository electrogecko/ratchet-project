// shelf-compile-profile: g8_opt_stack_nosched1_ps2eeas
// shelf-hoist-only: D_001D9AF8 D_001D9AFC D_001D9B00 D_001D9B04

typedef struct { // 0x3c
    /* 0x00 */ float *pos;
    /* 0x04 */ float *size;
    /* 0x08 */ float *pad;
    /* 0x0c */ int *color;
    /* 0x10 */ float *visible;
    /* 0x14 */ char gap[24];
    /* 0x2c */ float *angle;
    /* 0x30 */ int id;
    /* 0x34 */ float *anim;
    /* 0x38 */ unsigned char gap1[2];
    /* 0x3a */ unsigned char split;
} Image;

extern int *D_002412A0;
extern int D_00249250;
extern float D_00249258;
extern float D_001D9AF8, D_001D9AFC, D_001D9B00, D_001D9B04;
extern void guiDrawAnimAtFrame_Metropolis(float *, float, float, float, float, int, float);

void guiAnimImageBehaviorRender_Metropolis(Image *img)
{
    register float x __asm__("$f12");
    register float y __asm__("$f13");
    register float h __asm__("$f2");
    register int color __asm__("$5");
    register float *size __asm__("$6");
    register int mode __asm__("$2");
    register int one __asm__("$3");
    register float zero __asm__("$f1") = 0.f;
    float scale;

    __asm__ ("" : "+f"(zero));
    if (*img->visible == zero || !img->anim)
        return;

    x = y = zero;
    if (img->split) {
        if (*D_002412A0 >= 2) {
            if (*D_002412A0 >= 3) {
                x = D_001D9B00;
                y = D_001D9B04;
            } else {
                x = D_001D9AF8;
                y = D_001D9AFC;
            }
        }
    }

    y = img->pos[1] + y;
    x = img->pos[0] + x;
    size = img->size;
    color = *img->color;
    h = size[1];
    scale = D_00249258;

    /* Keep the layout read and comparison constant before the scaled height. */
    mode = D_00249250;
    one = 1;
    __asm__ ("" : : "r"(mode), "r"(one), "f"(x), "f"(y));

    {
        register float height __asm__("$f15") = h * scale + 0.f;

        __asm__ ("" : "+f"(height) : : "memory");
        guiDrawAnimAtFrame_Metropolis(img->anim, x, y, size[0], height, color, *img->angle);
    }
}
