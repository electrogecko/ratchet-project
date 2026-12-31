// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DC7BC

typedef unsigned char u8;
typedef unsigned short u16;

typedef struct { u8 header[72]; u8 *seq[0]; } Class;
typedef struct { u8 data[28]; int offsets[0]; } Sequence;
typedef struct {
    u8 pad[56];
    int clear, unused60;
    short first, pad66, count, pad70, last, pad74[5];
    u8 *hero;
    int pad88[3];
    u8 *data, *output, *input;
    int pad112[3];
    short low, high;
    u8 gap[288];
    u8 *slots[0];
} Fade;

extern Fade D_259180;
extern u8 *D_001DC7BC;
extern void func_1264E0(int);
extern void assetDecompressWadPayload_Metropolis(void *, void *);
extern void mobyInitFromOClass_Metropolis(u8 *, int);
extern u8 *vaMobyCreateFunc_Metropolis(int, int);

#define MODEL (*(u8 **)(obj + 36))
#define SLOT(i) D_259180.slots[i]

void levelStreamFadeSpawnPreviewMobys_Metropolis(void)
{
    u8 *base, *seq, *obj, *vars;
    int *offsets;
    u8 *model;
    Fade *state = &D_259180;
    int i, j, range, oclass;

    func_1264E0(0);
    assetDecompressWadPayload_Metropolis(state->input, state->output);
    func_1264E0(0);

    base = state->output;
    state->clear = 0;
    offsets = (int *)(base + 20);
    state->first = *(int *)base;
    range = *(int *)(base + 4);
    state->last = *(int *)(base + 8);
    state->count = *(u16 *)(base + 12);
    state->data = base + *(int *)(base + 16);
    if (range) {
        state->low = range;
        state->high = (range >> 16) + 1;
    }

    for (i = 0; i < D_259180.count; i++) {
        seq = base + *offsets++;
        oclass = *(int *)seq;
        seq += 12;
        vars = base + *(int *)seq;
        seq += 4;
        if (oclass == 533 || oclass == 4305)
            oclass = 3412;

        obj = SLOT(i);
        if (!obj) {
            if (!oclass) {
                obj = D_001DC7BC;
                mobyInitFromOClass_Metropolis(obj, 0);
            } else {
                obj = vaMobyCreateFunc_Metropolis(oclass, 0);
            }
            *(u16 *)(obj + 52) |= 6;
            *(u16 *)(obj + 50) = 511;
            obj[98] = 255;
            *(unsigned long *)(obj + 56) = 0x38383800000000UL;
            *(int *)(obj + 152) = 0;
            *(short *)(obj + 180) = 0;
            if (MODEL[6])
                obj[99] = 24;
            obj[67] = obj[66] = MODEL[12]++;
            SLOT(i) = obj;
            if (*(short *)(obj + 170) == 3412)
                D_259180.hero = obj;
        }

        /* Bind the sequence even on reuse. Its offsets are relative to the sequence. */
        *(u8 **)(obj + 104) = vars;
        model = MODEL;
        ((Class *)model)->seq[obj[66]] = seq;
        for (j = 0; j < seq[16]; j++)
            ((Sequence *)seq)->offsets[j] = (int)seq + ((Sequence *)seq)->offsets[j];
    }
}
