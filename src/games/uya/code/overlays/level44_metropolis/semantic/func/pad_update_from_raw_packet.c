/* Raw DualShock packet decoding, history, transitions, and gesture detection.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

extern unsigned char g_padInvertHorizontal; /* 0x241477 */
extern int g_gameMode;                      /* 0x2412a8 */
extern int g_padRestrictionRelease;         /* 0x242b80 */

extern float vecLength3_Metropolis(const float *vector);
extern float vaFastArcTan_Metropolis(float y, float x);
extern float angleAbsDelta_Metropolis(float angle, float target);

#define PAD_U8(base, offset) \
    (*(unsigned char *)((unsigned char *)(base) + (offset)))
#define PAD_I8(base, offset) \
    (*(signed char *)((unsigned char *)(base) + (offset)))
#define PAD_I16(base, offset) \
    (*(short *)((unsigned char *)(base) + (offset)))
#define PAD_I32(base, offset) \
    (*(int *)((unsigned char *)(base) + (offset)))
#define PAD_U32(base, offset) \
    (*(unsigned int *)((unsigned char *)(base) + (offset)))
#define PAD_F32(base, offset) \
    (*(float *)((unsigned char *)(base) + (offset)))

static unsigned int padSwapHorizontalBits(unsigned int mask)
{
    if ((mask & 0x8000u) != 0)
        return (mask & ~0x8000u) | 0x2000u;
    if ((mask & 0x2000u) != 0)
        return (mask & ~0x2000u) | 0x8000u;
    return mask;
}

/* padUpdateFromRawPacket_Metropolis  609 instructions
 * contract : decode one raw packet into delayed pad state, transitions,
 *            directional masks, analog history, flick gesture, and key repeat
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the caller guarantees packet bytes 2/3; pressure bytes require a
 *            full 20-byte packet and all ring/count fields are trusted
 */
void padUpdateFromRawPacket_Metropolis(
    void *padState, const void *rawPacket, int packetLength)
{
    unsigned char *pad = (unsigned char *)padState;
    const unsigned char *raw = (const unsigned char *)rawPacket;
    int slot = PAD_I32(pad, 0x34C);
    float *slotAxes = (float *)(pad + 0x38C + slot * 0x40);
    unsigned int *slotButtons = (unsigned int *)(pad + 0x354 + slot * 4);
    unsigned int buttons;
    unsigned int oldButtons;
    unsigned int pressed;
    unsigned int released;
    float stick[2];
    float magnitude;
    float angle;
    int i;

    *slotButtons = ((((unsigned int)raw[2] << 8) | raw[3]) ^ 0xFFFFu);
    PAD_U32(pad, 0x370 + slot * 4) = *slotButtons;
    for (i = 0; i < 16; ++i)
        slotAxes[i] = 0.0f;

    if (packetLength > 7) {
        for (i = 0; i < 4; ++i) {
            int delta = (int)raw[4 + i] - 0x7F;
            int distance = delta < 0 ? -delta : delta;
            if (distance > 0x2F) {
                float value = (float)(distance - 0x30) / 76.0f;
                if (value > 1.0f)
                    value = 1.0f;
                if (raw[4 + i] < 0x7F)
                    value = -value;
                slotAxes[i] = value;
            }
        }
    }
    if (packetLength > 0x13) {
        for (i = 4; i < 16; ++i)
            slotAxes[i] = (float)raw[i + 4] * (1.0f / 255.0f);
    }

    if (g_padInvertHorizontal != 0) {
        slotAxes[2] = -slotAxes[2];
        slotAxes[0] = -slotAxes[0];
        *slotButtons = padSwapHorizontalBits(*slotButtons);
        PAD_U32(pad, 0x370 + slot * 4) = *slotButtons;
    }
    if (g_gameMode == 7) {
        if (slotAxes[2] < 0.0f) *slotButtons |= 0x8000u;
        if (slotAxes[2] > 0.0f) *slotButtons |= 0x2000u;
        if (slotAxes[3] < 0.0f) *slotButtons |= 0x1000u;
        if (slotAxes[3] > 0.0f) *slotButtons |= 0x4000u;
    }

    if (PAD_I32(pad, 0x350) < PAD_I32(pad, 0x568)) {
        PAD_U32(pad, 0x1A0) = PAD_U32(pad, 0x1AC);
        PAD_U32(pad, 0x1B0) = PAD_U32(pad, 0x1BC);
    } else {
        int delayed = (slot - PAD_I32(pad, 0x568) + 7) % 7;
        PAD_U32(pad, 0x1A0) = PAD_U32(pad, 0x354 + delayed * 4);
        PAD_U32(pad, 0x1B0) = PAD_U32(pad, 0x370 + delayed * 4);
        for (i = 0; i < 16; ++i)
            PAD_F32(pad, 0x100 + i * 4) =
                PAD_F32(pad, 0x38C + delayed * 0x40 + i * 4);
    }
    PAD_I32(pad, 0x350)++;
    PAD_I32(pad, 0x34C) = (slot + 1) % 7;
    if (PAD_I32(pad, 0x350) > PAD_I32(pad, 0x568))
        PAD_I32(pad, 0x350) = PAD_I32(pad, 0x568);
    for (i = 0; i < 16; ++i)
        PAD_F32(pad, 0x140 + i * 4) = PAD_F32(pad, 0x100 + i * 4);

    PAD_I32(pad, 0x1D8) =
        PAD_F32(pad, 0x108) != 0.0f || PAD_F32(pad, 0x10C) != 0.0f;
    buttons = PAD_U32(pad, 0x1A0);
    if (PAD_F32(pad, 0x108) < 0.0f) buttons |= 0x8000u;
    if (PAD_F32(pad, 0x108) > 0.0f) buttons |= 0x2000u;
    if (PAD_F32(pad, 0x10C) < 0.0f) buttons |= 0x1000u;
    if (PAD_F32(pad, 0x10C) > 0.0f) buttons |= 0x4000u;

    oldButtons = PAD_U32(pad, 0x1AC);
    pressed = ~oldButtons & buttons;
    released = ~buttons & oldButtons;
    PAD_I32(pad, 0x1D4) = (buttons & 0xF000u) == 0;
    PAD_I32(pad, 0x1D0) = buttons == 0;
    PAD_U32(pad, 0x1B4) = ~oldButtons & PAD_U32(pad, 0x1B0);
    PAD_U32(pad, 0x1B8) = ~buttons & PAD_U32(pad, 0x1BC);
    PAD_U32(pad, 0x1C4) = pressed;
    PAD_U32(pad, 0x1C8) = released;
    PAD_U32(pad, 0x1A4) = pressed;
    PAD_U32(pad, 0x1A8) = released;
    PAD_U32(pad, 0x1C0) = buttons;
    PAD_U32(pad, 0x348) = buttons;

    if (g_padInvertHorizontal != 0) {
        PAD_F32(pad, 0x148) = -PAD_F32(pad, 0x148);
        PAD_F32(pad, 0x140) = -PAD_F32(pad, 0x140);
        PAD_U32(pad, 0x1C0) = padSwapHorizontalBits(PAD_U32(pad, 0x1C0));
        PAD_U32(pad, 0x1C4) = padSwapHorizontalBits(PAD_U32(pad, 0x1C4));
        PAD_U32(pad, 0x1C8) = padSwapHorizontalBits(PAD_U32(pad, 0x1C8));
    }

    if (PAD_I32(pad, 0x1CC) == 1) {
        PAD_U32(pad, 0x1A0) &= 0xFFFFAFCFu;
        PAD_U32(pad, 0x1A4) &= 0xFFFFAFCFu;
        PAD_U32(pad, 0x1A8) &= 0xFFFFAFCFu;
        PAD_U32(pad, 0x100) = 0;
        PAD_U32(pad, 0x104) = 0;
        if (g_padRestrictionRelease != 0)
            PAD_I32(pad, 0x1CC) = 0;
    }
    if (PAD_I32(pad, 0x1CC) == 2) {
        PAD_U32(pad, 0x1A0) &= 0x900u;
        PAD_U32(pad, 0x1A4) &= 0x900u;
        PAD_U32(pad, 0x1A8) &= 0x900u;
        PAD_U32(pad, 0x1B0) &= 0x900u;
        PAD_I32(pad, 0x1D4) = 1;
        PAD_U32(pad, 0x108) = 0;
        PAD_U32(pad, 0x10C) = 0;
        if (g_padRestrictionRelease != 0)
            PAD_I32(pad, 0x1CC) = 0;
    }

    stick[0] = PAD_F32(pad, 0x108);
    stick[1] = PAD_F32(pad, 0x10C);
    magnitude = vecLength3_Metropolis(stick);
    angle = vaFastArcTan_Metropolis(stick[0], stick[1]);
    PAD_F32(pad, 0x2D0 + PAD_I16(pad, 0x18E) * 4) = magnitude;
    PAD_F32(pad, 0x258 + PAD_I16(pad, 0x18E) * 4) = angle;

    if (magnitude > 0.9f) {
        int history = (PAD_I16(pad, 0x18E) + 29) % 30;
        int age = 1;
        if (PAD_F32(pad, 0x2D0 + history * 4) <= 0.9f) {
            while (PAD_F32(pad, 0x2D0 + history * 4) >= 0.25f) {
                ++age;
                --history;
                if (age > 3)
                    goto pad_flick_low_scan_done;
                history %= 30;
                if (PAD_F32(pad, 0x2D0 + history * 4) > 0.9f)
                    goto pad_flick_low_scan_done;
            }
            PAD_U32(pad, 0x1A4) |= 0x10000u;
        }
pad_flick_low_scan_done:
        if ((PAD_U32(pad, 0x1A4) & 0x10000u) == 0) {
            for (age = 1; age < 5; ++age) {
                int index = (PAD_I16(pad, 0x18E) - age + 30) % 30;
                if (angleAbsDelta_Metropolis(
                        PAD_F32(pad, 0x258 + index * 4), angle) > 0.9599311f) {
                    PAD_U32(pad, 0x1A4) |= 0x10000u;
                    break;
                }
            }
        }
    }

    if (g_gameMode != -1) {
        int history = PAD_I16(pad, 0x18E);
        PAD_U32(pad, 0x1E0 + history * 4) = PAD_U32(pad, 0x1A4);
        PAD_I32(pad, 0x190)++;
        PAD_I16(pad, 0x18E) = (short)((history + 1) % 30);
        if (PAD_I32(pad, 0x190) > 30)
            PAD_I32(pad, 0x190) = 30;
    }

    if (PAD_U8(pad, 0x54E) != 0) {
        if (PAD_U32(pad, 0x1A0) == 0) {
            PAD_U8(pad, 0x54F) = PAD_U8(pad, 0x54D);
        } else if (PAD_U32(pad, 0x1A0) == PAD_U32(pad, 0x1AC)) {
            PAD_U8(pad, 0x54F)--;
            if (PAD_U8(pad, 0x54F) != 0 && PAD_U8(pad, 0x54F) != 0xFFu)
                return;
            PAD_U32(pad, 0x1A4) = PAD_U32(pad, 0x1A0);
            PAD_U8(pad, 0x54F) = PAD_U8(pad, 0x54E);
        } else {
            PAD_U8(pad, 0x54F) = PAD_U8(pad, 0x54D);
        }
    }
}
