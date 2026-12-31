typedef struct { unsigned uv, metrics; } Glyph;
extern Glyph *D_002415CC;

#define WIDTH(i) ((D_002415CC[i].metrics >> 17) & 63)
#define ADVANCE(i) ((D_002415CC[i].metrics >> 9) & 255)

extern int fontGetGlyphCount_Metropolis(void);

int fontGetMaxGlyphSize_Metropolis(float *width, float *advance, int fixed)
{
    int result = 0;

    *width = 0.f;
    *advance = 0.f;
    if (D_002415CC) {
        if (fixed) {
            *width = WIDTH(65);
            *advance = ADVANCE(65) * .25f;
            result = 1;
        } else {
            int count = fontGetGlyphCount_Metropolis();
            unsigned best = 0;
            int i;

            if (count > 0) {
                for (i = 0; i < count; i++) {
                    unsigned w = WIDTH(i);
                    if (w > best) {
                        best = w;
                        *advance = ADVANCE(i) * .25f;
                    }
                }
                *width = best;
                result = 1;
            }
        }
    }

    return result;
}
