/* Duplicate effect-texture initializers and an unnamed render-window helper
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void renderBuildTextureWindowPacket_Metropolis(
    int xBits, int yBits, int mask, int enabled);                    /* 0x4591b8 */
extern void vaVU0_addGSRegister_Metropolis(
    int reg, unsigned long long value);                              /* 0x4c1548 */
extern void renderEmitScreenStripClearPacket_Metropolis(
    int width, int height);                                         /* 0x4595e0 */

/* func_003CC120  34 instructions
 * contract : (0x88-byte effect-texture state) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : field meanings are inferred from effect-texture callers
 *
 * ## THIS IS BYTE-FOR-BYTE DUPLICATED AT 0X4518C8
 *
 * Both retail bodies materialize the same constants and issue the same stores
 * in the same nonlinear order. They remain separate functions here; sharing a
 * C helper would erase the original duplication and its matchability evidence.
 */
void func_003CC120(unsigned char *state)
{
    *(float *)(state + 0x3C) = 1.0f;
    *(unsigned long long *)(state + 0x80) = 0x0000FF9000000260ull;
    *(float *)(state + 0x14) = -1.0f;
    *(unsigned long long *)(state + 0x70) = 0;
    *(int *)(state + 0x50) = 0;
    *(int *)(state + 0x54) = 0;
    *(float *)(state + 0x58) = 1.0f;
    *(int *)(state + 0x5C) = 0;
    *(int *)(state + 0x60) = 0;
    *(float *)(state + 0x64) = 1.0f;
    *(float *)(state + 0x68) = 1.0f;
    *(float *)(state + 0x6C) = 1.0f;
    *(float *)(state + 0x08) = -1.0f;
    *(float *)(state + 0x18) = 1.0f;
    *(float *)(state + 0x28) = -1.0f;
    *(float *)(state + 0x38) = 1.0f;
    *(float *)(state + 0x04) = -1.0f;
    *(float *)(state + 0x24) = 1.0f;
    *(float *)(state + 0x34) = 1.0f;
    *(int *)(state + 0x00) = 0;
    *(int *)(state + 0x10) = 0;
    *(int *)(state + 0x20) = 0;
    *(int *)(state + 0x30) = 0;
    *(float *)(state + 0x0C) = 1.0f;
    *(float *)(state + 0x1C) = 1.0f;
    *(float *)(state + 0x2C) = 1.0f;
}

/* func_00449820  34 instructions
 * contract : (two texture-window bit counts) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : negative inputs retain masked-shift behavior rather than being rejected
 *
 * ## THE SUM CLAMPS ONLY ON THE SIGNED UPPER SIDE
 *
 * Sums >=17 become 16, but negative sums survive and the variable shift uses
 * their low five bits. Retail clears the middle mask bits, emits two fixed GS
 * writes around a 256x256 strip clear, and repeats the second GS write.
 */
void func_00449820(int xBits, int yBits)
{
    int sum = xBits + yBits;
    int shifted;
    int mask;
    int high;

    if (sum >= 17)
        sum = 16;
    shifted = (int)(4u << ((unsigned int)sum & 31));
    high = (0x003FF000 - shifted) >> 13;
    mask = (int)((unsigned int)high << 13);

    renderBuildTextureWindowPacket_Metropolis(xBits, yBits, mask, 1);
    vaVU0_addGSRegister_Metropolis(0x47, 0x00030000ull);
    vaVU0_addGSRegister_Metropolis(0x42, 0x0000008000000044ull);
    renderEmitScreenStripClearPacket_Metropolis(0x100, 0x100);
    vaVU0_addGSRegister_Metropolis(0x42, 0x0000008000000044ull);
}

/* func_004518C8  34 instructions
 * contract : (0x88-byte effect-texture state) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : field meanings are inferred from effect-texture callers
 *
 * ## RETAIL REPEATS 0X3CC120 IN FULL
 */
void func_004518C8(unsigned char *state)
{
    *(float *)(state + 0x3C) = 1.0f;
    *(unsigned long long *)(state + 0x80) = 0x0000FF9000000260ull;
    *(float *)(state + 0x14) = -1.0f;
    *(unsigned long long *)(state + 0x70) = 0;
    *(int *)(state + 0x50) = 0;
    *(int *)(state + 0x54) = 0;
    *(float *)(state + 0x58) = 1.0f;
    *(int *)(state + 0x5C) = 0;
    *(int *)(state + 0x60) = 0;
    *(float *)(state + 0x64) = 1.0f;
    *(float *)(state + 0x68) = 1.0f;
    *(float *)(state + 0x6C) = 1.0f;
    *(float *)(state + 0x08) = -1.0f;
    *(float *)(state + 0x18) = 1.0f;
    *(float *)(state + 0x28) = -1.0f;
    *(float *)(state + 0x38) = 1.0f;
    *(float *)(state + 0x04) = -1.0f;
    *(float *)(state + 0x24) = 1.0f;
    *(float *)(state + 0x34) = 1.0f;
    *(int *)(state + 0x00) = 0;
    *(int *)(state + 0x10) = 0;
    *(int *)(state + 0x20) = 0;
    *(int *)(state + 0x30) = 0;
    *(float *)(state + 0x0C) = 1.0f;
    *(float *)(state + 0x1C) = 1.0f;
    *(float *)(state + 0x2C) = 1.0f;
}
