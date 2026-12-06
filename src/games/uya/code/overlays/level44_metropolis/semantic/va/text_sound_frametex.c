/* Text measurement with kerning, sound emission with an attenuation budget, and lazy GS
 * texture residency (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int fontDecodePackedGlyphCode_Metropolis(const char *text, int offset, int *codeOut);
extern int soundFindFreeHandleSlot_Metropolis(void *owner);
extern int soundEvaluateEmitterAttenuation_Metropolis(void *slot, const float *pos,
                                                      void *a, int b);
extern int soundEvaluateAttenuationCurve_Metropolis(float distance, float radius,
                                                    void *def, int mode);
extern float vecDistance_Metropolis(const float *a, const float *b);

extern unsigned char *g_fontGlyphTable;   /* %gp / 0x2415cc -- 8 bytes per glyph */
extern unsigned char *g_fontKernTable;    /* 0x2415d0 */
extern float vaGAME_CAMERA_Metropolis[];  /* split-screen cameras, stride 0x46 quads */
extern int g_splitScreenLast;             /* 0x242a94 -- highest camera index */
extern int g_soundBudgetUsed;             /* 0x241268 */
extern int g_gsAllocCursor;               /* 0x240470 */
extern int g_frameTexResidentCount;       /* 0x24807c */
extern int g_texStampThreshold;           /* 0x1fc5d4 */

#define SOUND_SLOT_SIZE 0x80
#define SOUND_TABLE     0x1FE260

/* vaGetTextWidthFunc  168 instructions
 * contract : (float scale, const char *text, int length) -> int
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : Ghidra reports two unreachable blocks removed at `0x4539fc` and `0x453a60`;
 *            they are not represented here
 *
 * ## THE SCALE IS DIVIDED BY FOUR ONCE AND USED FOR EVERY *BEARING*, BUT NOT THE ADVANCE
 *
 * `fVar11 = scale * 0.25` measures the left and right side bearings and the kerning, while
 * the glyph's own advance uses the **unscaled** `scale`. So the two halves of a glyph's width
 * are in different units by a factor of four -- deliberate, since the packed fields have
 * different bit widths.
 *
 * ## THE FIRST GLYPH'S LEFT BEARING IS SUBTRACTED AT THE VERY END
 *
 * `fVar12` is computed before the loop from glyph 0 and subtracted from the accumulated
 * width in the return. So the measurement is "ink width", not "advance width" -- a string
 * starting with a wide-bearing glyph measures narrower than it advances.
 *
 * ## KERNING IS A LINKED SCAN WITH TWO TERMINATORS
 *
 * The pair table is entered at `kernTable + ((glyph[0] >> 2) & 0x3ffc)` and walked two shorts
 * at a time. It stops on a match, or when byte 7 of an entry is non-zero (end of the run), and
 * declines entirely when byte 3 of the *first* entry is non-zero. Two different sentinel bytes
 * at two different offsets guarding one loop.
 *
 * Kerning is only consulted when the *next* code is `> 0xf`, so the low sixteen codes are
 * control characters that never kern.
 *
 * ## A null byte in the text advances the offset but ends the loop
 *
 * `if (*p == 0) { offset++; done = true; }` -- the terminator is counted in the offset before
 * the loop exits, which matters because the caller passes an explicit length as well.
 */
int vaGetTextWidthFunc_Metropolis(float scale, const char *text, int length)
{
    unsigned int *glyph;
    short *kern;
    float quarter = scale * 0.25f;
    float width = 0.0f;
    float pending = 0.0f;
    float firstBearing;
    int offset = 0;
    int code = 0;
    int nextCode = 0;
    int more = 1;
    int adv;

    fontDecodePackedGlyphCode_Metropolis(text, 0, &code);
    firstBearing = (float)(int)-(*(unsigned int *)(g_fontGlyphTable + code * 8) >> 25)
                   * quarter;

    if (length != 0) {
        do {
            if (text[offset] == '\0') {
                offset++;
                more = 0;
            } else {
                adv = fontDecodePackedGlyphCode_Metropolis(text, offset, &code);
                glyph = (unsigned int *)(g_fontGlyphTable + code * 8);
                offset = offset + adv + 1;

                width += ((float)((glyph[1] >> 23) & 0x3F) * scale
                          - (float)(((glyph[0] >> 25) + 2) & 0xFC) * quarter);
                {
                    float rightBearing =
                        (pending + (float)(((glyph[1] >> 29) + 2) & 0xFC)) * quarter;

                    if (offset - 1 != length - 1) {
                        fontDecodePackedGlyphCode_Metropolis(text, offset, &nextCode);
                        if ((long long)nextCode > 0xF) {
                            if ((glyph[0] & 0xFFF0) == 0) {
                                pending = 0.0f;
                            } else {
                                int amount = 0;

                                kern = (short *)(g_fontKernTable
                                                 + ((glyph[0] >> 2) & 0x3FFC));
                                if (kern != 0 && *((char *)kern + 3) == 0) {
                                    short probe = kern[0];

                                    while ((long long)probe != (long long)nextCode) {
                                        if (*((char *)kern + 7) != 0) {
                                            goto noKern;
                                        }
                                        probe = kern[2];
                                        kern += 2;
                                    }
                                    amount = (int)(char)kern[1];
                                }
                            noKern:
                                pending = (float)amount * quarter;
                            }
                            width += rightBearing;
                        }
                    }
                }
            }
        } while (more && offset != length);
    }

    return (int)(width - firstBearing);
}

/* vaSoundPlayFunc  169 instructions
 * contract : (unsigned char *def, unsigned int flags, void *owner, const float *position)
 *            -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the tail past the attenuation test is truncated in the export
 *
 * ## A FLAG BIT AND A DEFINITION BYTE MUST DISAGREE FOR THE SOUND TO PLAY
 *
 *     quiet = (def[0x18] == 0);
 *     if (flags & 4) { if (quiet) return; }
 *     else           { if (!quiet) return; }
 *
 * So bit 2 of the flags selects *which* value of `def[0x18]` is acceptable, and the other is
 * rejected. Not a mask test -- an equality requirement between two independent things.
 *
 * ## ATTENUATION IS SUMMED ACROSS EVERY SPLIT-SCREEN CAMERA
 *
 * With more than one viewport, the loop walks `vaGAME_CAMERA_Metropolis` at a stride of `0x46`
 * quads, computes a distance per camera and **adds** the curve results together. The total is
 * then clamped to `0x400 - g_soundBudgetUsed`.
 *
 * So a sound audible to two players is twice as loud in the budget as one audible to one, and
 * the global budget is what stops a crowded frame from starving later sounds.
 *
 * ## THE CUTOFF IS 32, TESTED AFTER THE CLAMP
 *
 * `if (attenuation > 0x1f)` gates the rest of the setup. A sound whose summed attenuation
 * falls below 32 -- because it is distant, or because the budget is nearly exhausted -- is
 * allocated a slot, has ten fields written, and is then abandoned.
 *
 * ## A null position with a null owner forces two flag bits on
 *
 * `flags |= 0x11` and the position is zeroed. Bit 4 is the "no attenuation" bit tested just
 * below, so an ownerless positionless sound skips the distance work entirely.
 *
 * ## An owned sound copies the owner's position and adds 1.0 to its y
 *
 * `pos = owner->+0x10; pos[1] += 1.0f` -- a fixed one-unit lift, presumably to raise the
 * emitter off the floor.
 */
void vaSoundPlayFunc_Metropolis(unsigned char *def, unsigned int flags, void *owner,
                                const float *position)
{
    unsigned char *slot;
    int handle;
    int attenuation = 0;
    int i;

    if ((flags & 4) != 0) {
        if (def[0x18] == 0) {
            return;
        }
    } else if (def[0x18] != 0) {
        return;
    }

    handle = soundFindFreeHandleSlot_Metropolis(owner);
    if (handle < 0) {
        return;
    }
    slot = (unsigned char *)(SOUND_TABLE + handle * SOUND_SLOT_SIZE);

    *(int *)(slot + 0x54) = 0;
    *(unsigned char **)(slot + 0x04) = def;
    *(short *)(slot + 0x0A) = -1;
    *(short *)(slot + 0x08) = *(short *)(def + 0x1A);
    *(unsigned int *)(slot + 0x50) = 0xBF800000;   /* -1.0f */
    *(int *)(slot + 0x1C) = 0;
    *(int *)(slot + 0x40) = 0;
    *(long long *)(slot + 0x30) = 0;
    *(long long *)(slot + 0x38) = 0;

    if (position == 0 && owner == 0) {
        flags |= 0x11;
        *(long long *)(slot + 0x20) = 0;
        *(long long *)(slot + 0x28) = 0;
    } else if (owner == 0) {
        *(long long *)(slot + 0x20) = *(long long *)&position[0];
        *(long long *)(slot + 0x28) = *(long long *)&position[2];
    } else {
        *(long long *)(slot + 0x20) = *(long long *)((unsigned char *)owner + 0x10);
        *(long long *)(slot + 0x28) = *(long long *)((unsigned char *)owner + 0x18);
        *(float *)(slot + 0x28) = *(float *)(slot + 0x28) + 1.0f;
    }

    if ((flags & 0x10) == 0) {
        if (g_splitScreenLast == 0) {
            attenuation = soundEvaluateEmitterAttenuation_Metropolis(
                slot, (const float *)(slot + 0x20), 0, 0);
        } else {
            const float *camera = vaGAME_CAMERA_Metropolis;

            for (i = 0; i < g_splitScreenLast + 1; i++) {
                float distance =
                    vecDistance_Metropolis((const float *)(slot + 0x20), camera);

                camera += 0x46 * 4;
                attenuation += soundEvaluateAttenuationCurve_Metropolis(
                    distance, *(float *)(*(unsigned char **)(slot + 0x04) + 4),
                    *(void **)(slot + 0x04), 1);
            }
            if (attenuation >= 0x400 - g_soundBudgetUsed) {
                attenuation = 0x400 - g_soundBudgetUsed;
            }
        }
    }

    if (attenuation > 0x1F) {
        *(unsigned int *)(slot + 0x58) = flags;
        slot[0x10] = 7;
        *(short *)(slot + 0x0E) = 0;
        /* ... emitter start, truncated in the export ... */
    }
}

/* vaGetFrameTex  137 instructions
 * contract : (int frameIndex) -> unsigned long long
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Ensures a texture and its palette are resident in GS memory, recording both in an upload
 * list, and returns the assembled GS texture register.
 *
 * ## IT BUILDS THE SAME 64-BIT REGISTER AS `vaConstructEffectTex`
 *
 * Same `1 << max(logW - 6, 0)` at bit 14, same `logW`/`logH` at bits 26 and 30, same
 * `0x400000000` and sign bit. The **third** independent construction of that layout, after
 * `vaConstructEffectTex` (batch 78) and `vaLoadTexToGs`'s byte-wide mip field (batch 88).
 *
 * ## THE FORMAT FIELD FLIPS ON A STALENESS COMPARISON
 *
 * `format = (paletteAddr < g_texStampThreshold >> 8) ? 0x1b : 0x13` -- so a texture whose GS
 * address sits below the current stamp gets a different format code. The same
 * `>> 8` stamp comparison `vaSetupGifPaging` uses to age its residency table (batch 88).
 *
 * ## THE RESIDENCY LIST IS CAPPED AT 64 AND SILENTLY DROPS PAST IT
 *
 * `if (count < 0x40)` guards the entry writes but **not** the GS allocation -- so past 64
 * entries a texture still consumes GS memory and still returns a valid register, it just never
 * gets uploaded. The count is only incremented when something was written.
 *
 * ## The palette reservation is a flat 0x400, the texture's depends on its size
 *
 * `1 << ((max(logW, logH) & 0xf) << 1)` for the texture, which is `4^n` rather than the
 * `2^(w+h)` that `vaLoadTexToGs` uses. Two different size formulas in one system.
 *
 * ## A stale pair writes four list fields before either half is allocated
 *
 * The `(*paletteAddr == 0) || (*texAddr == 0)` block pre-fills the entry with defaults
 * (`0x3ff0` twice, `5` twice) and is then partly overwritten by whichever half actually
 * allocates. Emitted as written.
 */
unsigned long long vaGetFrameTex_Metropolis(int frameIndex)
{
    short *pair = (short *)(frameIndex * 4 + *(int *)0x248380);
    unsigned int *palette = (unsigned int *)(*(int *)0x248388 + pair[0] * 8);
    unsigned int *texture = (unsigned int *)(*(int *)0x248384 + pair[1] * 8);
    unsigned char *entry;
    int count = g_frameTexResidentCount;
    int wrote = 0;
    unsigned int mip;
    long long format;
    unsigned char logW;
    unsigned char logH;

    if (*(short *)(palette + 1) == 0 || *(short *)(texture + 1) == 0) {
        entry = (unsigned char *)(0x259C80 + count * 16);
        *(unsigned int *)(entry + 0x00) = palette[0];
        *(short *)(entry + 0x04) = 0;
        *(short *)(entry + 0x06) = 0x3FF0;
        *(unsigned int *)(entry + 0x08) = palette[0];
        *(short *)(entry + 0x0E) = 0x3FF0;
        entry[0x0D] = 5;
        entry[0x0C] = 5;
    }

    if (*(short *)(palette + 1) == 0) {
        *(short *)(palette + 1) = (short)((unsigned int)g_gsAllocCursor >> 8);
        wrote = (count < 0x40);
        g_gsAllocCursor += 0x400;
        if (wrote) {
            entry = (unsigned char *)(0x259C80 + count * 16);
            *(unsigned int *)(entry + 0x00) = palette[0];
            *(short *)(entry + 0x04) = 0;
            *(short *)(entry + 0x06) = *(short *)(palette + 1);
        }
    }

    if (*(short *)(texture + 1) == 0) {
        unsigned char maxLog;

        *(short *)(texture + 1) = (short)((unsigned int)g_gsAllocCursor >> 8);
        count = g_frameTexResidentCount;
        maxLog = *((unsigned char *)texture + 7);
        if (maxLog < *((unsigned char *)texture + 6)) {
            maxLog = *((unsigned char *)texture + 6);
        }
        g_gsAllocCursor += 1 << ((maxLog & 0xF) << 1);

        if (count < 0x40) {
            entry = (unsigned char *)(0x259C80 + count * 16);
            wrote = 1;
            *(unsigned int *)(entry + 0x08) = texture[0];
            entry[0x0C] = *((unsigned char *)texture + 6);
            entry[0x0D] = *((unsigned char *)texture + 7);
            *(short *)(entry + 0x0E) = *(short *)(texture + 1);
        }
    }

    if (wrote) {
        g_frameTexResidentCount++;
    }

    logW = *((unsigned char *)texture + 6);
    logH = *((unsigned char *)texture + 7);
    mip = (unsigned int)(logW - 6);
    if ((int)mip < 0) {
        mip = 0;
    }
    format = ((int)(unsigned int)*(unsigned short *)(texture + 1)
              < (g_texStampThreshold >> 8))
                 ? 0x1B
                 : 0x13;

    return (unsigned long long)*(unsigned short *)(texture + 1)
           | ((unsigned long long)(1 << (mip & 0x1F)) << 0x0E)
           | ((unsigned long long)format << 0x14)
           | ((unsigned long long)logW << 0x1A)
           | ((unsigned long long)logH << 0x1E)
           | ((unsigned long long)*(unsigned short *)(palette + 1) << 0x25)
           | 0x400000000ULL
           | 0x8000000000000000ULL;
}
