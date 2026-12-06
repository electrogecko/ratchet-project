/* Forwarded match-state packets, score application, and elapsed-time adjustment.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

extern unsigned char D_1A5F0C;
extern unsigned char D_1A5F0D;
extern int D_1A5FC0;
extern int D_1A5E54;
extern unsigned char D_1A6624;
extern float D_1A6BC8;
extern float D_1A6BDC;
extern float D_1A5ED8[];
extern int D_24073C;
extern unsigned char *D_2417C0;
extern void *D_2594A0[8];

extern int D_34F2E0;
extern int D_34F2E4;
extern int D_34F2E8;
extern int D_34F2EC;
extern int D_34F2F0;
extern unsigned char D_34F2F8[];
extern unsigned char D_34F318[];
extern unsigned char D_34F328[];
extern unsigned char D_34F330[];
extern unsigned char D_34F358[];
extern unsigned short D_34F478[];
extern int D_34F4D0;
extern unsigned char *D_34F4EC;
extern unsigned char *D_34F4F0;

extern void func_0x0014ad08(
    int destination, int channel, int resultCode, int transport,
    int packetSize, const void *packet);
extern void matchStateFinalizeEndState_Metropolis(int result);
extern int weaponAvailabilityMapWeaponIdToBitIndex_Metropolis(int weaponId);
extern void playerApplyWeaponRewardPacket_Metropolis(
    void *player, const void *packet);
extern void matchHudPushScoreEvent_Metropolis(
    int sourcePlayer, int targetPlayer, int eventType);
extern void matchStatePostScoreEventDelaySpin_Metropolis(void);
extern int func_0x00197640(int value);
extern void func_0x001962f8(void);

static void matchCopy8(void *destination, const void *source)
{
    unsigned char *out = (unsigned char *)destination;
    const unsigned char *in = (const unsigned char *)source;
    int i;

    for (i = 0; i < 8; ++i) {
        out[i] = in[i];
    }
}

/* matchStateSendForwardedSummaryPacket_Metropolis  82 instructions
 * contract : assemble and transmit the 104-byte forwarded match summary
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : six effective send arguments use a0-a3/t0/t1; the packet retains
 *            six uninitialized header bytes exactly as retail does
 *
 * ## RESULT CODE IS OUT-OF-BAND, NOT STORED IN THE PACKET
 * Packet +0x04/+0x08 receive D_34F2E0/D_34F2E4, +0x0c/+0x0d receive the two
 * one-byte state values, and +0x1c is -1. Bytes +0x00..+0x03 and +0x0e..+0x11
 * are deliberately never initialized by this routine.
 *
 * ## NINE EIGHT-BYTE BLOCKS AND EIGHT PLAYER BYTES FOLLOW
 * +0x20..+0x3f copy four blocks from D_34F2F8, +0x40..+0x4f two from
 * D_34F478, then D_34F318/D_34F328/D_34F330 occupy +0x50/+0x58/+0x60.
 * Packet +0x12..+0x19 take the low byte of eight words at D_34F4EC +0x88.
 * The global pending flag clears even when the transport-disabled gate skips
 * the final send.
 */
void matchStateSendForwardedSummaryPacket_Metropolis(int resultCode)
{
    unsigned char packet[104];
    int i;

    *(int *)(packet + 0x04) = D_34F2E0;
    *(int *)(packet + 0x08) = D_34F2E4;
    packet[0x0C] = (unsigned char)D_34F2E8;
    packet[0x0D] = (unsigned char)D_34F2EC;
    *(int *)(packet + 0x1C) = -1;

    for (i = 0; i < 4; ++i) {
        matchCopy8(packet + 0x20 + i * 8, D_34F2F8 + i * 8);
    }
    for (i = 0; i < 2; ++i) {
        matchCopy8(
            packet + 0x40 + i * 8,
            (unsigned char *)D_34F478 + i * 8);
    }
    matchCopy8(packet + 0x50, D_34F318);
    matchCopy8(packet + 0x58, D_34F328);
    matchCopy8(packet + 0x60, D_34F330);

    D_1A5F0C = 0;
    for (i = 0; i < 8; ++i) {
        packet[0x12 + i] = D_34F4EC[0x88 + i * 4];
    }

    if (D_1A5FC0 == 0) {
        func_0x0014ad08(
            D_1A6624 | 0x40, D_1A5E54, resultCode,
            D_24073C, 104, packet);
    }
}

/* matchStateReceiveForwardedSummaryPacket_Metropolis  94 instructions
 * contract : apply control, final-summary, or live-summary packet state
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : packet and both shared-state pointers are trusted; retail uses
 *            unaligned LDL/LDR/SDL/SDR pairs for every eight-byte copy
 *
 * ## BYTE +0x0c IS AN UNSIGNED FOUR-WAY TAG
 * 0x81 is ignored. 0x80 sets routing byte D_1A6624 to 0x40. 0x82 restores the
 * nine summary blocks, two signed-short fields in D_34F4F0, result word +0x1c,
 * then finalizes with packet byte zero. Every other value replaces the live
 * scalar snapshot and eight low-byte player words, clearing D_1A5F0C.
 */
void matchStateReceiveForwardedSummaryPacket_Metropolis(void *packetPointer)
{
    unsigned char *packet = (unsigned char *)packetPointer;
    unsigned int tag = packet[0x0C];
    int i;

    if (tag == 0x81) {
        return;
    }
    if (tag == 0x80) {
        D_1A6624 = 0x40;
        return;
    }
    if (tag == 0x82) {
        for (i = 0; i < 4; ++i) {
            matchCopy8(D_34F2F8 + i * 8, packet + 0x20 + i * 8);
        }
        for (i = 0; i < 2; ++i) {
            matchCopy8(
                (unsigned char *)D_34F478 + i * 8,
                packet + 0x40 + i * 8);
        }
        matchCopy8(D_34F318, packet + 0x50);
        matchCopy8(D_34F328, packet + 0x58);
        matchCopy8(D_34F330, packet + 0x60);
        *(int *)(D_34F4F0 + 0x0C) = *(short *)(packet + 0x10);
        *(int *)(D_34F4F0 + 0x08) = *(short *)(packet + 0x0E);
        D_34F2F0 = *(int *)(packet + 0x1C);
        matchStateFinalizeEndState_Metropolis(packet[0]);
        return;
    }

    D_34F2E8 = packet[0x0C];
    D_34F2EC = packet[0x0D];
    D_34F2E0 = *(int *)(packet + 0x04);
    D_34F2E4 = *(int *)(packet + 0x08);
    D_1A5F0C = 0;
    for (i = 0; i < 8; ++i) {
        *(unsigned int *)(D_34F4EC + 0x88 + i * 4) = packet[0x12 + i];
    }
}

/* matchStateApplyForwardedScoreEvent_Metropolis  92 instructions
 * contract : apply source/target totals and per-weapon counters from one score
 *            event, reward a live local source, then publish the HUD event
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : signed packet player ids and mapped weapon indices feed unchecked
 *            fixed-stride shared tables after their explicit nonnegative gates
 *
 * ## SOURCE AND TARGET USE INTERLEAVED HALFWORD TOTALS
 * Source byte +0 increments D_34F2F8 + source*4; target byte +2 increments
 * D_34F2F8 + target*4 +2. A valid weapon id (signed byte +3) also increments
 * the matching half of a 0x24-byte player row at D_34F358.
 *
 * A live local source receives the full packet through the reward helper. A
 * target event whose word +0x08 is -1 additionally increments byte
 * D_34F478[target]. HUD publication and the post-event delay spin occur even
 * when both player ids are negative, unless global D_34F4D0 suppresses all work.
 */
void matchStateApplyForwardedScoreEvent_Metropolis(void *packetPointer)
{
    unsigned char *packet = (unsigned char *)packetPointer;
    int source = *(signed char *)(packet + 0x00);
    int target = *(signed char *)(packet + 0x02);
    int weaponIndex = weaponAvailabilityMapWeaponIdToBitIndex_Metropolis(
        *(signed char *)(packet + 0x03));

    if (D_34F4D0 != 0) {
        return;
    }

    if (source >= 0) {
        unsigned char *player;
        ++*(unsigned short *)(D_34F2F8 + source * 4);
        player = (unsigned char *)D_2594A0[source];
        if (player != 0 && player[0x1A14] != 0) {
            playerApplyWeaponRewardPacket_Metropolis(player, packet);
        }
        if (weaponIndex >= 0) {
            ++*(unsigned short *)(
                D_34F358 + source * 0x24 + weaponIndex * 4);
        }
    }

    if (target >= 0) {
        ++*(unsigned short *)(D_34F2F8 + target * 4 + 2);
        if (weaponIndex >= 0) {
            ++*(unsigned short *)(
                D_34F358 + target * 0x24 + weaponIndex * 4 + 2);
        }
        if (*(int *)(packet + 0x08) == -1) {
            ++D_34F478[target];
        }
    }

    matchHudPushScoreEvent_Metropolis(
        source, target, *(signed char *)(packet + 0x04));
    matchStatePostScoreEventDelaySpin_Metropolis();
}

/* matchStateApplyElapsedTimeAdjustment_Metropolis  109 instructions
 * contract : validate a multi-player/multi-slot topology and, when eligible,
 *            subtract the shared elapsed adjustment from the active timer
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : player slot ids index an eight-byte stack map without bounds
 *            checks; network-player pointers are double-dereferenced unchecked
 *
 * ## ELIGIBILITY REQUIRES TWO PLAYERS AND TWO DISTINCT SLOT IDS
 * The routine starts optimistic in D_1A5F0D. It counts all live players,
 * distinct +0x2548 ids, and active-local +0x1a14 players. Players whose
 * `*(player+0x2558)[0]` network keys match must also have the same +0x2548 id;
 * any mismatch clears eligibility.
 *
 * More than one active-local player also clears eligibility when D_1A6BDC is
 * ordered <=0. Fewer than two total players or two distinct ids clears it.
 * D_1A5F0C is then set regardless. If still eligible, the mode-derived timer
 * at D_1A5ED8 is decremented by D_1A6BC8 and the shared refresh runs.
 */
void matchStateApplyElapsedTimeAdjustment_Metropolis(void)
{
    unsigned char seenSlotIds[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    int distinctSlotCount = 0;
    int playerCount = 0;
    int activeLocalCount = 0;
    int i;

    D_1A5F0D = 1;
    for (i = 0; i < 8; ++i) {
        unsigned char *player = (unsigned char *)D_2594A0[i];
        int j;

        if (player == 0) {
            continue;
        }

        if (seenSlotIds[*(int *)(player + 0x2548)] == 0) {
            seenSlotIds[*(int *)(player + 0x2548)] = 1;
            ++distinctSlotCount;
        }
        ++playerCount;
        if (player[0x1A14] != 0) {
            ++activeLocalCount;
        }

        for (j = i + 1; j < 8; ++j) {
            unsigned char *later = (unsigned char *)D_2594A0[j];
            if (later != 0 &&
                **(int **)(later + 0x2558) ==
                    **(int **)(player + 0x2558) &&
                *(int *)(later + 0x2548) !=
                    *(int *)(player + 0x2548)) {
                D_1A5F0D = 0;
                break;
            }
        }
    }

    if (activeLocalCount > 1 && D_1A6BDC <= 0.0f) {
        D_1A5F0D = 0;
    }
    if (D_1A5F0D == 0 || playerCount < 2 || distinctSlotCount < 2) {
        D_1A5F0D = 0;
    }

    D_1A5F0C = 1;
    if (D_1A5F0D != 0) {
        int timerIndex = func_0x00197640(*(int *)(D_2417C0 + 0x180));
        D_1A5ED8[timerIndex] -= D_1A6BC8;
        func_0x001962f8();
    }
}
