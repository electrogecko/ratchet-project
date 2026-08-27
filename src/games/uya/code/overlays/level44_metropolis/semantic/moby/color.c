/* Moby colour accessors (Task 13, semantic reconstruction -- not linked).
 *
 * These four are the reason to start the moby cluster here: they are small, they
 * come in get/set pairs that cross-check each other, and they test a field pair
 * imported from horizon rather than derived on this project.
 *
 * ## The 64-bit access is not a 64-bit field
 *
 * Every one of them uses `ld`/`sd` at +0x38 -- a 64-bit access. Read carelessly
 * that says "+0x38 is an 8-byte colour field", which would overwrite horizon's
 * `lights` at +0x38 and delete `primaryColor` at +0x3c.
 *
 * It does not. The R5900 compiler coalesces two adjacent 32-bit fields into one
 * doubleword access. Little-endian, so for `ld` at +0x38:
 *
 *     bits  0-31  <- +0x38   lights
 *     bits 32-63  <- +0x3c   primaryColor
 *
 * mobySetColorRgb zero-extends the low half (`dsll32`/`dsrl32`) before OR-ing the
 * components in above bit 32 -- i.e. it *preserves* lights and writes only
 * primaryColor. So horizon's layout is confirmed, not contradicted.
 *
 * Worth generalising: on this target a doubleword load or store is as likely to be
 * two adjacent fields as one wide one, and the difference is invisible unless you
 * check which halves get modified. Assuming the wide field would have produced a
 * struct change that broke every shelf including uya_overlay_types.h.
 */
#include "uya_overlay_types.h"

/* mobySetColorRgb  12 instructions
 * contract : (Moby *m, unsigned int r, unsigned int g, unsigned int b) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : the components are NOT masked here. Each is shifted into place
 *            unmasked, so a caller passing a value above 0xFF corrupts the
 *            neighbouring component. mobySetPackedColorRgb masks before calling;
 *            anything calling this directly is trusted to. Left unmasked to match.
 */
void mobySetColorRgb_Metropolis(Moby *m, unsigned int r, unsigned int g,
                                unsigned int b)
{
    m->primaryColor = r | (g << 8) | (b << 16);
}

/* mobyGetColorRgb  12 instructions
 * contract : (Moby *m, unsigned int *r, unsigned int *g, unsigned int *b) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : the exact inverse of mobySetColorRgb, and it *does* mask each
 *            component to 0xFF on the way out. Set trusts its caller, Get does
 *            not trust the field -- which is the sane direction for the asymmetry
 *            to run, and is why the pair reads as deliberate rather than sloppy.
 */
void mobyGetColorRgb_Metropolis(Moby *m, unsigned int *r, unsigned int *g,
                                unsigned int *b)
{
    unsigned int c = m->primaryColor;

    *r = c & 0xFF;
    *g = (c >> 8) & 0xFF;
    *b = (c >> 16) & 0xFF;
}

/* mobySetPackedColorRgb  11 instructions
 * contract : (Moby *m, int packed) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : unpacks 0x00BBGGRR into three components and forwards. The shifts are
 *            arithmetic (`sra`) but each result is masked to 0xFF immediately, so
 *            a negative packed value cannot leak sign bits into a component.
 */
void mobySetPackedColorRgb_Metropolis(Moby *m, int packed)
{
    mobySetColorRgb_Metropolis(m,
                               (unsigned int)(packed & 0xFF),
                               (unsigned int)((packed >> 8) & 0xFF),
                               (unsigned int)((packed >> 16) & 0xFF));
}

/* mobySetPackedPathColorWord  8 instructions
 * contract : (Moby *m, unsigned int primary, unsigned int r, unsigned int g,
 *             unsigned int b) -> void
 * confidence: high on the arithmetic; the field naming is horizon's
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : five arguments, so this relies on the EE ABI passing the fifth in
 *            $t0. That is the documented convention ($4-$11 for integer
 *            arguments) and the disassembly matches it, but it is worth naming
 *            because a wrong arity here would silently shift every component.
 *
 * The only function in the group that writes BOTH halves of the doubleword: the
 * caller's word goes to primaryColor, and a packed r/g/b triple goes to lights.
 * That is the clearest evidence that the two fields really are separate and
 * adjacent -- one call writing two independently-sourced values into one `sd`.
 */
void mobySetPackedPathColorWord_Metropolis(Moby *m, unsigned int primary,
                                           unsigned int r, unsigned int g,
                                           unsigned int b)
{
    m->lights = r | (g << 8) | (b << 16);
    m->primaryColor = primary;
}
