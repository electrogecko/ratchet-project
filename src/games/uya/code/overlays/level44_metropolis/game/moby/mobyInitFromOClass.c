// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned char u8;
typedef unsigned short u16;
extern u8 *D_002485DC;
extern u8 D_26E850[];
extern short D_26E670[];
extern void *D_270850[], *D_26E1C0[];
extern u8 *D_26DE00[];
extern void memFill32_Metropolis(void *, int, int);
extern void mobyAnimRefreshFramePointers_Metropolis(u8 *);

#define FLAGS (*(u16 *)(obj + 52))
#define MODEL (*(u8 **)(obj + 36))
#define ANIM (*(u8 **)(MODEL + 72))
#define UPDATE (*(void **)(obj + 100))

void mobyInitFromOClass_Metropolis(u8 *obj, int oclass)
{
    memFill32_Metropolis(obj, 0, 256);

    obj[34] = D_26E850[oclass];
    obj[35] = 128;
    obj[168] = 255;
    obj[33] = 255;
    obj[97] = 255;
    obj[98] = 255;
    *(unsigned int *)(obj + 172) = (unsigned int)((obj - D_002485DC) >> 8) << 16;
    *(short *)(obj + 170) = oclass;
    obj[110] = 0;
    *(unsigned long *)(obj + 56) = 0x40404000000000UL;
    *(u16 *)(obj + 54) = 32640;
    obj[108] = 255;
    obj[164] = 127;
    obj[166] = 128;
    obj[109] = 255;
    obj[165] = 127;
    obj[167] = 128;

    /* A class mismatch uses the fallback update table without binding a model. */
    if (D_26E670[obj[34]] != oclass) {
        FLAGS |= 5;
        MODEL = 0;
        *(void **)(obj + 152) = 0;
        UPDATE = D_270850[obj[34]];
        if (!UPDATE)
            FLAGS |= 2;
        return;
    }

    UPDATE = D_26E1C0[obj[34]];
    if (!UPDATE)
        FLAGS |= 2;

    MODEL = D_26DE00[obj[34]];
    obj[98] = MODEL[14];
    FLAGS |= *(u16 *)(MODEL + 68);
    *(void **)(obj + 152) = *(void **)(MODEL + 16);
    *(float *)(obj + 44) = *(float *)(MODEL + 36);
    *(float *)(obj + 72) = 1.0f;
    *(float *)(obj + 76) = 1.0f;
    if (*(void **)(MODEL + 64)) {
        FLAGS |= 16;
        *(void **)(obj + 120) = *(void **)(MODEL + 64);
    }
    if (MODEL[15]) {
        obj[111] = 24;
        FLAGS |= 0x400;
        *(int *)(obj + 112) = 0;
        *(int *)(obj + 116) = 0;
        obj[189] = 0;
    }
    if (MODEL[6])
        obj[99] = 24;

    if (ANIM) {
        mobyAnimRefreshFramePointers_Metropolis(obj);
        if (ANIM[16] > 1)
            FLAGS &= ~2;
        if (MODEL[12] == 1 && ANIM[16] < 2) {
            *(float *)(obj + 72) = 0.0f;
            if (*(signed char *)(ANIM + 17) < 0)
                FLAGS |= 64;
        }
    }
    obj[126] |= MODEL[71];
}
