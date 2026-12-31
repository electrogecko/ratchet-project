// shelf-compile-profile: g8_opt_stack_eeas_loop6_packed_g8

typedef unsigned long Packed;

typedef struct {
    short x, y, z, size;
    short scaleOffset, scaleCount;
    short translationOffset, translationCount;
    Packed data[1];
} Frame;

typedef struct {
    char pad[24];
    float (*positions)[4];
} Model;

extern Packed D_002F6CC0[][4], D_002F6CC8[][4], D_002F6CD0[][4];
extern Packed vecToPackedShortsScaled_Metropolis(const float *, float);

void playerBuildWeaponMobyAnimFrame_Metropolis(void *unused, int *map, Frame *frame, Model *model, int extra)
{
    Packed *out = frame->data;
    int i;
    register int scales __asm__("$22");
    register int translations __asm__("$21");
    register int count __asm__("$6");
    int j, k;
    int scaleOffset, translationStart;

    *out++ = 0x7fff000000000000UL;
    count = 1;
    for (i = 1; map[i] >= 0; ++i) {
        *out++ = D_002F6CC0[map[i]][0];
        count++;
    }

    if (extra > 0) {
        do {
            *out++ = 0x7fff000000000000UL;
            extra--;
            count++;
        } while (extra);
    }

    scales = 0;
    j = 1;
    scaleOffset = count * 8;
    for (; map[j] >= 0; ++j) {
        Packed value = D_002F6CC8[map[j]][0];
        if (value != 0x100010001000UL) {
            *out = value;
            ((short *)out)[3] = j | -32768;
            ++out;
            ++scales;
        }
    }

    translationStart = count + scales;
    translations = 0;
    for (k = 1; map[k] >= 0; ++k) {
        Packed value = D_002F6CD0[map[k]][0];
        if (value != (vecToPackedShortsScaled_Metropolis(model->positions[k], 1.0f) & 0xffffffffffffUL)) {
            *out = value;
            ((short *)out)[3] = k;
            ++out;
            ++translations;
        }
    }

    if ((int)out & 15)
        *out++ = 0;

    /* Keep the translation offset live across header size calculation. */
    {
        register int start __asm__("$4") = translationStart;
        __asm__ volatile ("" : "+r"(out) : "r"(start));
        {
            int end = (int)out - 16;
            __asm__ ("" : "+r"(end), "+r"(start));
            frame->translationCount = translations;
            end = (end - (int)frame) >> 4;
            {
                register int bytes __asm__("$3") = start * 8;
                __asm__ ("" : "+r"(scales), "+r"(bytes), "+r"(end) : : "$5");
                frame->scaleCount = scales;
                {
                    register int offset __asm__("$5") = scaleOffset;
                    frame->scaleOffset = offset;
                }
                frame->size = end;
                frame->translationOffset = bytes;
            }
            __asm__ volatile ("" : : "m"(frame->translationOffset));
            frame->y = 0;
            frame->z = 0;
            frame->x = 0;
        }
    }
}
