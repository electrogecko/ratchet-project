/* Stream-fade preview moby decompression, creation, and relocation
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char *g_levelStreamFadePreviewPayload_Metropolis;      /* 0x2591e8 */
extern void *g_levelStreamFadePreviewTransferBuffer_Metropolis;        /* 0x2591ec */
extern short g_levelStreamFadePreviewHeaderCount0_Metropolis;          /* 0x2591c0 */
extern short g_levelStreamFadePreviewMobyCount_Metropolis;             /* 0x2591c4 */
extern short g_levelStreamFadePreviewHeaderCount8_Metropolis;          /* 0x2591c8 */
extern int g_levelStreamFadePreviewState_Metropolis;                   /* 0x2591b8 */
extern unsigned char *g_levelStreamFadePreviewHeaderPayload_Metropolis;/* 0x2591e4 */
extern short g_levelStreamFadePreviewRangeBegin_Metropolis;            /* 0x2591fc */
extern short g_levelStreamFadePreviewRangeEnd_Metropolis;              /* 0x2591fe */
extern unsigned char *g_levelStreamFadePreviewMobys_Metropolis[];      /* 0x259320 */
extern unsigned char *g_levelStreamFadePrimaryMoby_Metropolis;         /* 0x24804c */
extern unsigned char *g_levelStreamFadeSpecialMoby_Metropolis;         /* 0x2591d4 */

extern void func_0x001264e0(int value);
extern int assetDecompressWadPayload_Metropolis(
    const void *source, void *destination);
extern void mobyInitFromOClass_Metropolis(void *moby, int oClass);
extern unsigned char *vaMobyCreateFunc_Metropolis(int oClass, int flags);

/* levelStreamFadeSpawnPreviewMobys  143 instructions
 * contract : () -> void; decompresses the preview payload, publishes its header, creates/reuses preview mobys, consumes class sequence slots, and relocates per-record pointer arrays
 * confidence: high -- decompressor direction, header offsets, class remaps, create/reuse split, moby/class fields, sequence mutation, pVar/sequence installs, and relocation loop are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : creation failures are dereferenced; counts and offsets are unchecked; record pointers are relocated in place and a second call relocates them again
 */
void levelStreamFadeSpawnPreviewMobys_Metropolis(void)
{
    unsigned char *payload;
    unsigned int *offsets;
    int i;

    func_0x001264e0(0);
    assetDecompressWadPayload_Metropolis(
        g_levelStreamFadePreviewTransferBuffer_Metropolis,
        g_levelStreamFadePreviewPayload_Metropolis);
    func_0x001264e0(0);

    payload = g_levelStreamFadePreviewPayload_Metropolis;
    g_levelStreamFadePreviewState_Metropolis = 0;
    g_levelStreamFadePreviewHeaderCount0_Metropolis =
        *(unsigned short *)(payload + 0x00);
    g_levelStreamFadePreviewHeaderCount8_Metropolis =
        *(unsigned short *)(payload + 0x08);
    g_levelStreamFadePreviewMobyCount_Metropolis =
        *(unsigned short *)(payload + 0x0C);
    g_levelStreamFadePreviewHeaderPayload_Metropolis =
        payload + *(unsigned int *)(payload + 0x10);
    if (*(int *)(payload + 0x04) != 0) {
        unsigned int range = *(unsigned int *)(payload + 0x04);
        g_levelStreamFadePreviewRangeBegin_Metropolis = (short)range;
        g_levelStreamFadePreviewRangeEnd_Metropolis =
            (short)((range >> 16) + 1);
    }

    offsets = (unsigned int *)(payload + 0x14);
    for (i = 0; i < g_levelStreamFadePreviewMobyCount_Metropolis; ++i) {
        unsigned char *record = payload + offsets[i];
        unsigned char *sequenceData = record + 0x10;
        unsigned char *moby = g_levelStreamFadePreviewMobys_Metropolis[i];
        int oClass = *(int *)(record + 0x00);
        unsigned char sequence;
        int j;

        if (oClass == 0x215 || oClass == 0x10D1)
            oClass = 0x0D54;
        if (moby == 0) {
            unsigned char *mobyClass;
            unsigned short modeBits;
            if (oClass == 0) {
                moby = g_levelStreamFadePrimaryMoby_Metropolis;
                mobyInitFromOClass_Metropolis(moby, 0);
            } else {
                moby = vaMobyCreateFunc_Metropolis(oClass, 0);
            }
            modeBits = *(unsigned short *)(moby + 0x34);
            *(short *)(moby + 0x32) = 0x01FF;
            *(unsigned short *)(moby + 0x34) = modeBits | 6;
            moby[0x62] = 0xFF;
            *(unsigned int *)(moby + 0x38) = 0;
            *(unsigned int *)(moby + 0x3C) = 0x00383838;
            *(void **)(moby + 0x98) = 0;
            *(short *)(moby + 0xB4) = 0;
            mobyClass = *(unsigned char **)(moby + 0x24);
            if (mobyClass[0x06] != 0)
                moby[0x63] = 0x18;
            sequence = mobyClass[0x0C];
            mobyClass[0x0C] = sequence + 1;
            moby[0x43] = sequence;
            moby[0x42] = sequence;
            g_levelStreamFadePreviewMobys_Metropolis[i] = moby;
            if (*(short *)(moby + 0xAA) == 0x0D54)
                g_levelStreamFadeSpecialMoby_Metropolis = moby;
        }

        sequence = moby[0x42];
        *(unsigned char **)(moby + 0x68) =
            payload + *(unsigned int *)(record + 0x0C);
        *(unsigned char **)(*(unsigned char **)(moby + 0x24) +
                            0x48 + sequence * 4) = sequenceData;
        for (j = 0; j < sequenceData[0x10]; ++j) {
            unsigned int *pointer =
                (unsigned int *)(sequenceData + 0x1C + j * 4);
            *pointer += (unsigned int)sequenceData;
        }
    }
}
