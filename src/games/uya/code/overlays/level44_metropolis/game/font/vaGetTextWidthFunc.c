// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8

typedef struct { unsigned uv, metrics; } Glyph;
typedef struct { short id; signed char value; unsigned char end; } Pair;

extern Glyph *D_002415CC;
extern Pair *D_002415D0;
extern int fontDecodePackedGlyphCode_Metropolis(const unsigned char *, int, int *);

static inline int kerning(Pair *pair, int code)
{
    register int value __asm__("$2");

    if (pair) {
        for (; !pair->end; pair++)
            if (pair->id == code) {
                value = pair->value;
                goto done;
            }
    }
    value = 0;

done:
    return value;
}

int vaGetTextWidthFunc_Metropolis(const unsigned char *text, int length, float scale)
{
    register Glyph *font __asm__("$4");
    int i, code = 0, next = 0, active = 1;
    float quarter = scale * .25f;
    float width, lead;
    register float adjust __asm__("$f21");

    fontDecodePackedGlyphCode_Metropolis(text, 0, &code);
    font = D_002415CC;
    adjust = 0.f;
    __asm__ ("" : "+f"(adjust));
    width = adjust;
    lead = -(int)(font[code].uv >> 25) * quarter;

    for (i = 0; active && i != length; i++) {
        if (!text[i])
            active = 0;
        else {
            Glyph *glyph;
            float extra, body, left;

            i += fontDecodePackedGlyphCode_Metropolis(text, i, &code);
            glyph = &D_002415CC[code];
            body = ((glyph->metrics >> 23) & 63) * scale;
            left = (int)(((glyph->uv >> 25) + 2) & 0xfc) * quarter;
            extra = (adjust + (((glyph->metrics >> 29) + 2) & 0xfc)) * quarter;
            width += body - left;

            if (i != length - 1) {
                fontDecodePackedGlyphCode_Metropolis(text, i + 1, &next);
                if (next >= 16) {
                    if (glyph->uv & 0xfff0)
                        adjust = kerning((Pair *)((unsigned)D_002415D0 +
                                         ((glyph->uv >> 2) & 0x3ffc)), next) * quarter;
                    else
                        adjust = 0.f;
                    width += extra;
                }
            }
        }
    }

    return width - lead;
}
