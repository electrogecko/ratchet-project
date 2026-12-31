/* shelf-compile-profile: g8_opt_stack_ps2eeas */

#include "uya_overlay_types.h"
extern void vecScale_Metropolis(float, float *, const float *);

int chunkUnpackCollisionData_Metropolis(Moby *moby, float outSamples[][4], int maxSamples)
{
    unsigned char *mobyClass = (unsigned char *)moby->pClass;
    unsigned char *collision = *(unsigned char **)(mobyClass + 0x10);
    int sampleCount;
    const short *packed;
    float scale;
    int i;

    if (collision == 0)
        return 0;

    {
        int packedByteCount = *(int *)(collision + 0x0c);
        int rounded = packedByteCount;
        if (packedByteCount < 0)
            rounded += 7;
        sampleCount = rounded >> 3;
    }

    if (maxSamples < sampleCount)
        sampleCount = maxSamples;

    packed = (const short *)(collision + *(int *)(collision + 0x04) + 0x10);
    scale = moby->scale * 0.0009765625f;

    for (i = 0; i < sampleCount; ++i) {
        outSamples[i][0] = (float)packed[0];
        outSamples[i][1] = (float)packed[1];
        outSamples[i][2] = (float)packed[2];
        vecScale_Metropolis(scale, outSamples[i], outSamples[i]);
        outSamples[i][3] = 1.0f;
        packed += 4;
    }

    return sampleCount;
}
