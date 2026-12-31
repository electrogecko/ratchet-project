#include "metropolis_magnitude.h"

typedef struct {
    unsigned long packet; /* 64 bits with this EE ABI */
    short y, x;
    unsigned char width, height;
    short type;
} FrameTexture;

extern FrameTexture D_0025A080[];
extern int D_00248080;

static __inline__ int leadingBits(int value)
{
    int count;
    __asm__ ("plzcw %0,%1" : "=r" (count) : "r" (value));
    return count;
}

void levelLoadBuildFrameTexTable_Metropolis(int *data, int count)
{
    FrameTexture *out = D_0025A080;

    D_00248080 = 0;
    while (D_00248080 < count) {
        int x = *data++ >> 6;
        int y = *data++ >> 6;
        int width = *data++;
        int height = *data++;
        int widthBits, heightBits;

        out->x = x;
        out->y = y;
        out->type = 19;
        if (width < 0) {
            out->type = 20;
            width = signedMagnitude(width);
            height = signedMagnitude(height);
        }
        widthBits = leadingBits(width);
        heightBits = leadingBits(height);
        out->width = 30 - widthBits;
        out->height = 30 - heightBits;
        out->packet = 0;
        D_00248080++;
        out++;
    }
}
