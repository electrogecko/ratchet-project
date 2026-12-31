// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct { unsigned uv, metrics; } Glyph;
extern Glyph *D_002415CC;

#define WIDTH(i) ((D_002415CC[i].metrics >> 17) & 63)
#define ADVANCE(i) ((D_002415CC[i].metrics >> 9) & 255)

extern int fontDecodePackedGlyphCode_Metropolis(const unsigned char *, int, int *);

int fontMeasureMaxGlyphAdvance_Metropolis(const unsigned char *text, int length, float scale)
{
    int i, code = 0, active = 1;
    float best = 0.f;

    for (i = 0; active && i != length; i++) {
        if (!text[i])
            active = 0;
        else {
            float size;
            i += fontDecodePackedGlyphCode_Metropolis(text, i, &code);
            size = WIDTH(code) * scale + ADVANCE(code) * scale * .25f;
            if (size > best)
                best = size;
        }
    }

    return best;
}
