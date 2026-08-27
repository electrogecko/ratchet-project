/* Low-level controller polling and pad-library negotiation state machine.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

typedef void (*PadPacketCallback)(
    void *padState, const void *packet, int packetLength, void *context);

extern unsigned char g_disconnectedPadPacket[32];             /* 0x2435c8 */

extern int func_0x0013cb00(int port, int slot);
extern int func_0x0013cdb8(int port, int slot, int selector, int value);
extern int func_0x0013c190(int port);
extern int func_0x0013ca88(int port, int slot, void *packet);
extern int func_0x0013cfa8(int port, int slot, void *actuatorState);
extern int func_0x0013cef0(int port, int slot, int mode, int lock);
extern int func_0x0013cc38(int port, int slot);
extern int func_0x0013cc98(int port, int slot, int mode, int value);
extern int func_0x0013d070(int port, int slot);
extern int func_0x0013d2a8(int port, int slot);
extern int func_0x0013d308(int port, int slot);
extern void padUpdateFromRawPacket_Metropolis(
    void *padState, const void *packet, unsigned int packetLength);/* 0x487f40 */

#define PAD_I32(base, offset) \
    (*(int *)((unsigned char *)(base) + (offset)))
#define PAD_U8(base, offset) \
    (*(unsigned char *)((unsigned char *)(base) + (offset)))
#define PAD_PTR(base, offset) \
    (*(void **)((unsigned char *)(base) + (offset)))

/* padPollControllerAndUpdate_Metropolis  255 instructions
 * contract : poll one physical pad, run its mode/actuator negotiation phase,
 *            and publish valid packets through the optional callback and parser
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : low-level library calls retain address-based names; every pad-state
 *            field and callback/context pointer is trusted
 */
void padPollControllerAndUpdate_Metropolis(void *padState)
{
    unsigned char *pad = (unsigned char *)padState;
    int port = PAD_U8(pad, 0x54c);
    int slot = PAD_U8(pad, 0x557);
    int oldFrameValue;
    int status;
    int phase;

    PAD_I32(pad, 0x1a0) = 0;
    oldFrameValue = PAD_I32(pad, 0x1b0);
    PAD_I32(pad, 0x1b0) = 0;
    PAD_I32(pad, 0x1ac) = PAD_I32(pad, 0x348);
    PAD_I32(pad, 0x1bc) = oldFrameValue;

    status = func_0x0013cb00(port, slot);
    PAD_I32(pad, 0x19c) = status;
    if (status == 0)
        PAD_I32(pad, 0x198) = 0;
    phase = PAD_I32(pad, 0x198);

    switch (phase) {
    case 0:
        if (status == 6 || status == 2) {
            int mode = func_0x0013cdb8(port, slot, 1, 0);
            int secondaryMode;

            PAD_I32(pad, 0x560) = mode;
            if (mode == 0)
                return;
            secondaryMode = func_0x0013cdb8(port, slot, 2, 0);
            PAD_I32(pad, 0x564) = secondaryMode;
            if (secondaryMode > 0)
                PAD_I32(pad, 0x560) = secondaryMode;
            PAD_I32(pad, 0x55c) = 0;

            mode = PAD_I32(pad, 0x560);
            if (mode == 4)
                PAD_I32(pad, 0x198) = 40;
            else if (mode == 7)
                PAD_I32(pad, 0x198) = 70;
            else
                PAD_I32(pad, 0x198) = 99;
        } else {
            PadPacketCallback callback =
                (PadPacketCallback)PAD_PTR(pad, 0x56c);

            if (callback != 0) {
                callback(pad, g_disconnectedPadPacket, 32,
                    PAD_PTR(pad, 0x570));
            }
            padUpdateFromRawPacket_Metropolis(
                pad, g_disconnectedPadPacket, 32);
            PAD_U8(pad, 0x558) = 0;
        }
        return;

    case 40:
        if (func_0x0013cdb8(port, slot, 2, 0) == 0) {
            PAD_I32(pad, 0x198) = 99;
            return;
        }
        ++PAD_I32(pad, 0x198);
        /* Retail deliberately falls through and attempts phase 41 immediately. */
    case 41:
        if (func_0x0013cef0(port, slot, 1, 3) != 1)
            return;
        ++PAD_I32(pad, 0x198);
        return;

    case 42:
        if (func_0x0013cc38(port, slot) == 1)
            --PAD_I32(pad, 0x198);
        if (func_0x0013cc38(port, slot) == 0)
            PAD_I32(pad, 0x198) = 0;
        return;

    case 70:
    {
        int byteIndex;

        if (func_0x0013cc98(port, slot, -1, 0) == 0)
            PAD_I32(pad, 0x198) = 99;
        PAD_U8(pad, 0x552) = 1;
        PAD_U8(pad, 0x551) = 0;
        for (byteIndex = 0x553; byteIndex < 0x557; ++byteIndex)
            PAD_U8(pad, byteIndex) = 0xff;
        if (func_0x0013d070(port, slot) == 0)
            return;
        ++PAD_I32(pad, 0x198);
        return;
    }

    case 71:
    case 77:
        if (func_0x0013cc38(port, slot) == 1)
            --PAD_I32(pad, 0x198);
        if (func_0x0013cc38(port, slot) != 0)
            return;
        ++PAD_I32(pad, 0x198);
        return;

    case 72:
        if (func_0x0013d2a8(port, slot) == 0) {
            PAD_I32(pad, 0x55c) = 0;
            PAD_I32(pad, 0x198) = 99;
        } else {
            PAD_I32(pad, 0x198) = 76;
        }
        return;

    case 76:
        if (func_0x0013d308(port, slot) == 0) {
            PAD_I32(pad, 0x198) = 72;
            return;
        }
        ++PAD_I32(pad, 0x198);
        return;

    case 78:
        PAD_I32(pad, 0x198) = 99;
        return;

    default:
    {
        unsigned char *rawPacket = pad + 0x574;

        if (PAD_U8(pad, 0x558) == 0)
            PAD_U8(pad, 0x550) = (unsigned char)func_0x0013c190(port);
        PAD_U8(pad, 0x558) = 1;
        if (status != 6 && status != 2)
            return;
        if (func_0x0013ca88(port, slot, rawPacket) == 0)
            return;

        if (rawPacket[0] == 0) {
            unsigned int packetLength =
                ((unsigned int)rawPacket[1] & 0x0fu) * 2u + 2u;
            PadPacketCallback callback =
                (PadPacketCallback)PAD_PTR(pad, 0x56c);

            if (packetLength > 20u)
                packetLength = 20u;
            if (callback != 0) {
                callback(pad, rawPacket, (int)packetLength,
                    PAD_PTR(pad, 0x570));
            }
            padUpdateFromRawPacket_Metropolis(
                pad, rawPacket, packetLength);
            PAD_I32(pad, 0x1dc) = rawPacket[1];
        }

        if (PAD_I32(pad, 0x1dc) > 0) {
            int packetType = PAD_I32(pad, 0x1dc);
            int expectedType = PAD_I32(pad, 0x55c);

            if (expectedType == 0 || packetType == expectedType) {
                PAD_I32(pad, 0x55c) = packetType;
            } else {
                PAD_I32(pad, 0x55c) = 0;
                PAD_I32(pad, 0x198) = 0;
            }
        }

        func_0x0013cfa8(port, slot, pad + 0x188);
        PAD_U8(pad, 0x189) = 0;
        PAD_U8(pad, 0x188) = 0;
        return;
    }
    }
}
