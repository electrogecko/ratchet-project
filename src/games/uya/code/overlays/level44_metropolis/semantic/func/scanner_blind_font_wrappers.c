/* Scanner-blind font forwarding wrappers (Task 13, semantic reconstruction -- not linked). */

extern int fontGetMaxGlyphSize_Metropolis(
    float *outWidth, float *outHeight, int useFallbackGlyph);
extern void fontSetColorEscapeEnabled_Metropolis(unsigned char enabled);
extern int vaGetTextWidthFunc_Metropolis(
    float scale, const void *text, int maxLength);
extern void fontEnsureGsTextureCache_Metropolis(void);

/* fontGetCurrentMaxGlyphSize_Metropolis  7 instructions
 * contract : forwards all three glyph-size arguments and its boolean result
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int fontGetCurrentMaxGlyphSize_Metropolis(
    float *outWidth, float *outHeight, int useFallbackGlyph)
{
    return fontGetMaxGlyphSize_Metropolis(
        outWidth, outHeight, useFallbackGlyph);
}

/* fontEnableColorEscapes_Metropolis  7 instructions
 * contract : () -> enable font color escapes
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void fontEnableColorEscapes_Metropolis(void)
{
    fontSetColorEscapeEnabled_Metropolis(1);
}

/* fontDisableColorEscapes_Metropolis  7 instructions
 * contract : () -> disable font color escapes
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void fontDisableColorEscapes_Metropolis(void)
{
    fontSetColorEscapeEnabled_Metropolis(0);
}

/* fontGetTextWidthScaled_Metropolis  7 instructions
 * contract : forwards scale/text/maximum length and returns measured width
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int fontGetTextWidthScaled_Metropolis(
    float scale, const void *text, int maxLength)
{
    return vaGetTextWidthFunc_Metropolis(scale, text, maxLength);
}

/* fontPrintUnitScale_Metropolis  7 instructions
 * contract : forwards scale/text/maximum length and returns measured width
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the authoritative symbol says Print, but raw callers and registers
 *            prove this is another width-query forwarding entry
 */
int fontPrintUnitScale_Metropolis(
    float scale, const void *text, int maxLength)
{
    return vaGetTextWidthFunc_Metropolis(scale, text, maxLength);
}

/* fontRefreshGsTextureCache_Metropolis  7 instructions
 * contract : () -> ensure the font GS texture cache
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void fontRefreshGsTextureCache_Metropolis(void)
{
    fontEnsureGsTextureCache_Metropolis();
}
