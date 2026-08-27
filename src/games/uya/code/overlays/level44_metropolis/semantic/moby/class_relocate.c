/* Moby class record relocation (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void levelLoadBuildSpritePackets_Metropolis(void *data, unsigned char *textures);

extern unsigned char g_texturePalettes[];     /* 0x1fc5d0, +0x20 holds a shift base */
extern unsigned char g_textureDescriptors[];  /* 0x264d00, 0x18-byte entries */
extern unsigned char g_mobyOClassIndexMap[];  /* 0x26e850 */
extern unsigned char g_mobyClassQuadCache[];  /* 0x271a70, 16 bytes per class */

/* mobyRelocateClassRecord  199 instructions
 * contract : (unsigned char *record, void *spriteArg, unsigned char *textureMap,
 *             int oClass) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none, but the field list is long and positional. Every pointer field
 *            below is identified only by "it is a non-zero offset that gets the
 *            record base added to it".
 *
 * Converts a freshly loaded class record from file-relative offsets to absolute
 * pointers, remaps texture indices, and builds sprite packets.
 *
 * ## The relocation idiom, and why the zero test is not optional
 *
 * Every field follows `if (offset != 0) field = base + offset`. A zero offset means
 * "absent" and must stay zero -- relocating it would produce a pointer to the
 * record's own header, which is a valid address and therefore never faults. This is
 * the failure mode that does not crash.
 *
 * ## Two list terminators, again
 *
 * The material list at +0x20 ends when a link word goes negative, exactly as in
 * mobyRenderPatchClassMaterialRegs, and its per-entry byte list ends at 0xFF. The
 * byte list here is *rewritten in place* through the caller's texture map, so the
 * same bytes that terminate the walk are also the values being remapped -- the
 * loop reads the next byte after storing the current one, which is what keeps the
 * 0xFF terminator from being remapped into something else.
 *
 * ## A count that lives in two nibbles
 *
 * `record[+0x0b]` packs a stride in its low nibble and a count in its high one, the
 * same field mobyRenderFlushDeferredPacketList reads. Their product scaled by 1024
 * backs the material base off to find a preceding table.
 *
 * ## Texture indices resolve two different ways
 *
 * With a texture map, an index selects a 16-byte entry and takes a halfword at
 * +0x0a, offset by a global shifted right 8. Without one, it selects a 0x18-byte
 * descriptor and extracts 14 bits from bit 37 of a doubleword. Two encodings for
 * the same output slot, chosen by whether the caller supplied a map.
 *
 * ## Sequence records get a default
 *
 * When `record[+0x08]` is zero, any sequence whose +0x10 is below 2 is forced to 1.
 * So a zero or one frame count becomes exactly one -- a sequence can never have
 * zero frames after relocation, which the animation code relies on when it clamps
 * `frame` to `count - 1`.
 */
void mobyRelocateClassRecord_Metropolis(unsigned char *record, void *spriteArg,
                                        unsigned char *textureMap, int oClass)
{
    unsigned char *base = record;
    int materialCount;
    int i;

    materialCount = record[0x04] + record[0x05] + record[0x06];
    if (record[0x2C] != 0) {
        materialCount += record[(unsigned int)record[0x2C] * 16 + 1];
    }

    if (*(unsigned int *)(base + 0x00) != 0) {
        unsigned char *p = base + *(unsigned int *)(base + 0x00);

        *(unsigned char **)(base + 0x00) = p;
        for (i = 0; i < materialCount; i++) {
            *(unsigned int *)(p + 0x00) += (unsigned int)base;
            *(unsigned int *)(p + 0x08) += (unsigned int)base;
            p += 0x10;
        }
    }

    if (*(unsigned int *)(base + 0x10) != 0) { *(unsigned int *)(base + 0x10) += (unsigned int)base; }
    if (*(unsigned int *)(base + 0x14) != 0) { *(unsigned int *)(base + 0x14) += (unsigned int)base; }
    if (*(unsigned int *)(base + 0x18) != 0) { *(unsigned int *)(base + 0x18) += (unsigned int)base; }

    if (*(unsigned int *)(base + 0x1C) != 0) {
        unsigned char *tbl;
        int n;

        *(unsigned int *)(base + 0x1C) += (unsigned int)base;
        tbl = *(unsigned char **)(base + 0x1C);
        n = *(int *)tbl;
        for (i = 0; i < n; i++) {
            *(unsigned int *)(tbl + 4 + i * 4) += (unsigned int)base;
        }
    }

    if (*(unsigned int *)(base + 0x20) != 0) {
        unsigned char *mat;

        *(unsigned int *)(base + 0x20) += (unsigned int)base;
        mat = *(unsigned char **)(base + 0x20);
        for (;;) {
            *(unsigned int *)(mat + 0x0C) += (unsigned int)base;
            if (mat[0] != 0xFF) {
                unsigned char *code = mat;

                while (*code != 0xFF) {
                    *code = textureMap[*code];
                    code++;
                }
            }
            if (*(int *)(mat + 0x0C) < 0) {
                break;
            }
            mat += 0x10;
        }
    }

    if (record[0x0B] != 0) {
        int count = record[0x0B] >> 4;
        int stride = record[0x0B] & 0xF;

        if (count != 0) {
            short *out = (short *)(*(unsigned char **)(base + 0x20)
                                   - ((unsigned int)(stride * count) << 10) - 0x10);
            unsigned char *src = textureMap;

            for (i = 0; i < count; i++) {
                if (spriteArg != 0) {
                    unsigned char *entry = (unsigned char *)spriteArg
                                         + ((unsigned int)*src << 4);

                    out[i] = (short)(*(short *)(entry + 0x0A)
                                     + (*(int *)(g_texturePalettes + 0x20) >> 8));
                } else {
                    unsigned char *desc = g_textureDescriptors
                                        + (unsigned int)*src * 0x18;

                    out[i] = (short)((*(unsigned long long *)desc >> 37) & 0x3FFF);
                }
                src++;
            }
        }
    }

    if (*(unsigned int *)(base + 0x28) != 0) { *(unsigned int *)(base + 0x28) += (unsigned int)base; }

    for (i = 0; i < record[0x0C]; i++) {
        unsigned char **slot = (unsigned char **)(base + 0x48 + i * 4);
        unsigned char *seq;
        int f;

        if (*slot == 0) {
            continue;
        }
        *slot = base + (unsigned int)*slot;
        seq = *slot;

        if (record[0x08] == 0 && seq[0x10] < 2) {
            seq[0x10] = 1;
        }
        if (*(unsigned int *)(seq + 0x14) != 0) {
            *(unsigned int *)(seq + 0x14) += (unsigned int)seq;
        }
        for (f = 0; f < seq[0x10]; f++) {
            *(unsigned int *)(seq + 0x1C + f * 4) += (unsigned int)base;
        }
    }

    if (oClass >= 0) {
        unsigned char *dst = g_mobyClassQuadCache
                           + ((unsigned int)g_mobyOClassIndexMap[oClass] << 4);
        int k;

        for (k = 0; k < 4; k++) {
            *(int *)(dst + k * 4) = *(int *)(textureMap + k * 4);
        }
    }

    if (*(unsigned int *)(base + 0x00) != 0) {
        levelLoadBuildSpritePackets_Metropolis(*(void **)(base + 0x00), spriteArg);
    }
    if (record[0x47] == 0xFF) {
        record[0x47] = 0;
    }
}
