/* Small shared font helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned int vaGSFrame_Metropolis;                   /* 0x248048 */
extern int fontGsTextureCacheFrame_Metropolis;              /* 0x24299c */
extern unsigned char fontColorEscapeEnabled_Metropolis;     /* 0x2429aa */

extern int vaGetTextWidthFunc_Metropolis(
    float scale, const void *text, int maxLength);

/* fontSetColorEscapeEnabled_Metropolis  2 instructions
 * contract : replace the inline-color escape enable byte
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * ## STORES THE CALLER'S BYTE WITHOUT NORMALIZING IT TO BOOLEAN
 */
void fontSetColorEscapeEnabled_Metropolis(unsigned char enabled)
{
    fontColorEscapeEnabled_Metropolis = enabled;
}

/* fontInvalidateGsTextureCache_Metropolis  5 instructions
 * contract : force the cached font texture frame to differ from this frame
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : unsigned frame zero deliberately wraps to 0xffffffff
 *
 * ## INVALIDATES BY RECORDING THE PREVIOUS GS FRAME
 */
void fontInvalidateGsTextureCache_Metropolis(void)
{
    fontGsTextureCacheFrame_Metropolis = (int)(vaGSFrame_Metropolis - 1u);
}

/* fontDecodePackedGlyphCode_Metropolis  15 instructions
 * contract : decode text[offset], optionally consuming one continuation byte
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : a high-bit byte reads offset+1 without a length check
 *
 * ## RETURNS THE NUMBER OF EXTRA BYTES CONSUMED (ZERO OR ONE)
 */
int fontDecodePackedGlyphCode_Metropolis(
    const void *text, int offset, int *outGlyphCode)
{
    const unsigned char *cursor = (const unsigned char *)text + offset;
    unsigned int lead = cursor[0];

    *outGlyphCode = (int)lead;
    if ((lead & 0x80u) == 0)
        return 0;

    *outGlyphCode = (int)(((lead & 0x7fu) << 8) | cursor[1]) + 0x7f;
    return 1;
}

/* fontGetTextWidthUnitScale_Metropolis  9 instructions
 * contract : measure text with scale fixed to 1.0
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : forwards the caller's pointer and maximum length unchanged
 *
 * ## WRAPS THE GENERAL WIDTH ROUTINE AT UNIT SCALE
 */
int fontGetTextWidthUnitScale_Metropolis(const void *text, int maxLength)
{
    return vaGetTextWidthFunc_Metropolis(1.0f, text, maxLength);
}
