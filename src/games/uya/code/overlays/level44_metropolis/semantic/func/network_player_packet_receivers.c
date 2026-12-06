/* Remaining player-object network packet receivers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"
#include <stdint.h>

extern void *g_vaPlayerStructArray_Metropolis[8]; /* 0x2594a0 */
extern unsigned char g_obfStoreA[];               /* 0x3b6fe0 */

extern void *vaFindPlayerByShortIdOrdinal_Metropolis(
    int playerShortId, int ordinal);
extern void memCopy_Metropolis(
    void *destination, const void *source, int bytes);
extern int compressedPoseExpandDelta_Metropolis(
    int mode, unsigned char *payload);
extern void func_0x0019b0d0(void *netPlayer, const void *packet);
extern void playerWeaponEventQueueEnqueue_Metropolis(
    unsigned char *queue, int flags, int when, int eventId,
    int slotIndex, const void *payload);
extern void playerApplyFeedbackPacket_Metropolis(
    void *player, const void *packet);

/* networkReceivePlayerObjectCompressedPosePacket_Metropolis  87 instructions
 * contract : align a variable pose packet when necessary, resolve its short-id
 *            ordinal, expand its pose delta for an online player, apply it, and
 *            return the consumed length (24/expanded+24/expanded+41)
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the 0x98-byte fallback copy trusts the packet source; pose expansion
 *            and the packet's header-defined payload are otherwise unchecked
 *
 * ## MISALIGNED INPUT ALONE IS SNAPSHOTTED; HEADER BIT 24 ADDS SEVENTEEN BYTES
 */
int networkReceivePlayerObjectCompressedPosePacket_Metropolis(
    void *unused0, void *unused1, int playerShortId,
    const void *packetInput)
{
    union {
        unsigned char bytes[0xA0];
        unsigned int words[0x28];
    } aligned;
    const unsigned char *packet = (const unsigned char *)packetInput;
    unsigned char *player;
    unsigned int guardedState = 0;
    int accept = 0;
    int result = 0x18;

    (void)unused0;
    (void)unused1;
    if (((uintptr_t)packet & 3u) != 0u) {
        memCopy_Metropolis(aligned.bytes, packet, 0x98);
        packet = aligned.bytes;
    }

    player = (unsigned char *)vaFindPlayerByShortIdOrdinal_Metropolis(
        playerShortId, (*(const unsigned int *)(packet + 0x14) >> 25) & 1u);
    if (player != 0) {
        unsigned char *field = player + 0x19E4;
        unsigned int marker = *field;

        if (marker != 0) {
            union {
                unsigned char bytes[8];
                unsigned int words[2];
            } gathered;
            unsigned int address = (unsigned int)(uintptr_t)field;
            unsigned int row = (address - marker) & 7u;
            unsigned int key;
            int index;

            for (index = 0; index < 8; ++index) {
                gathered.bytes[index] = g_obfStoreA[
                    (((row + index * 5u) & 7u) * 255u) + marker + 1u];
            }
            key = gathered.words[0] ^ address;
            guardedState = gathered.words[1] ^ key;
        }
    }
    if (player != 0 && guardedState != 0x92u) {
        unsigned char *netPlayer = *(unsigned char **)(player + 0x2558);

        if (netPlayer != 0 && *(void **)(netPlayer + 4) != 0)
            accept = 1;
    }
    if (accept) {
        int expanded = compressedPoseExpandDelta_Metropolis(
            *(const unsigned int *)(packet + 0x14) >> 28,
            (unsigned char *)packet + 0x18);

        result = expanded + 0x18;
        if ((*(const unsigned int *)(packet + 0x14) & 0x01000000u) != 0)
            result = expanded + 0x29;
        func_0x0019b0d0(*(void **)(player + 0x2558), packet);
    }
    return result;
}

/* networkReceivePlayerObjectState20Packet_Metropolis  65 instructions
 * contract : route a 32-byte state packet by its unmasked slot byte, set net-player
 *            flag bit one, and copy it to +0x1d0 only through the online guard
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : packet slot is trusted with no bounds check; destination storage and
 *            guarded gather are trusted
 *
 * ## SLOT BYTE IS NOT MASKED; THE RETURN IS ALWAYS 0X20
 */
int networkReceivePlayerObjectState20Packet_Metropolis(
    void *unused0, void *unused1, int unusedSourceClient,
    const unsigned char *packet)
{
    unsigned char *player;
    unsigned int guardedState = 0;
    int accept = 0;

    (void)unused0;
    (void)unused1;
    (void)unusedSourceClient;
    player = (unsigned char *)g_vaPlayerStructArray_Metropolis[packet[0]];
    if (player != 0) {
        unsigned char *field = player + 0x19E4;
        unsigned int marker = *field;

        if (marker != 0) {
            union {
                unsigned char bytes[8];
                unsigned int words[2];
            } gathered;
            unsigned int address = (unsigned int)(uintptr_t)field;
            unsigned int row = (address - marker) & 7u;
            unsigned int key;
            int index;

            for (index = 0; index < 8; ++index) {
                gathered.bytes[index] = g_obfStoreA[
                    (((row + index * 5u) & 7u) * 255u) + marker + 1u];
            }
            key = gathered.words[0] ^ address;
            guardedState = gathered.words[1] ^ key;
        }
    }
    if (player != 0 && guardedState != 0x92u) {
        unsigned char *netPlayer = *(unsigned char **)(player + 0x2558);

        if (netPlayer != 0 && *(void **)(netPlayer + 4) != 0)
            accept = 1;
    }
    if (accept) {
        unsigned char *netPlayer = *(unsigned char **)(player + 0x2558);

        *(unsigned int *)(netPlayer + 0x1AC) |= 2u;
        memCopy_Metropolis(netPlayer + 0x1D0, packet, 0x20);
    }
    return 0x20;
}

/* networkReceivePlayerWeaponStatePacket_Metropolis  71 instructions
 * contract : snapshot a 36-byte weapon event, route its low-nibble player slot,
 *            and enqueue all six event arguments only through the online guard
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the low-nibble player table slot and every event field are trusted
 *
 * ## GHIDRA DROPPED THE ZERO SLOT INDEX AND THE SNAPSHOT PAYLOAD POINTER
 */
int networkReceivePlayerWeaponStatePacket_Metropolis(
    void *unused0, void *unused1, int unusedSourceClient,
    const void *packet)
{
    union {
        unsigned char bytes[0x24];
        unsigned int words[9];
    } copy;
    unsigned int playerSlot;
    unsigned char *player;
    unsigned int guardedState = 0;
    int accept = 0;

    (void)unused0;
    (void)unused1;
    (void)unusedSourceClient;
    memCopy_Metropolis(copy.bytes, packet, 0x24);
    playerSlot = copy.bytes[2] & 0x0Fu;
    player = (unsigned char *)g_vaPlayerStructArray_Metropolis[playerSlot];
    if (player != 0) {
        unsigned char *field = player + 0x19E4;
        unsigned int marker = *field;

        if (marker != 0) {
            union {
                unsigned char bytes[8];
                unsigned int words[2];
            } gathered;
            unsigned int address = (unsigned int)(uintptr_t)field;
            unsigned int row = (address - marker) & 7u;
            unsigned int key;
            int index;

            for (index = 0; index < 8; ++index) {
                gathered.bytes[index] = g_obfStoreA[
                    (((row + index * 5u) & 7u) * 255u) + marker + 1u];
            }
            key = gathered.words[0] ^ address;
            guardedState = gathered.words[1] ^ key;
        }
    }
    if (player != 0 && guardedState != 0x92u) {
        unsigned char *netPlayer = *(unsigned char **)(player + 0x2558);

        if (netPlayer != 0 && *(void **)(netPlayer + 4) != 0)
            accept = 1;
    }
    if (accept) {
        player = (unsigned char *)g_vaPlayerStructArray_Metropolis[playerSlot];
        playerWeaponEventQueueEnqueue_Metropolis(
            player + 0x1A40, copy.bytes[3], *(int *)(copy.bytes + 4),
            *(short *)copy.bytes, 0, copy.bytes);
    }
    return 0x24;
}

/* networkReceivePlayerFeedbackPacket_Metropolis  64 instructions
 * contract : snapshot a 16-byte feedback packet, route its low-nibble slot from
 *            byte 13, and apply it only through the repeated online-player guard
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : packet fields and resolved player storage are trusted
 *
 * ## BYTE 13 SELECTS THE PLAYER; THE SNAPSHOT ITSELF REACHES THE APPLY CALLBACK
 */
int networkReceivePlayerFeedbackPacket_Metropolis(
    void *unused0, void *unused1, int unusedSourceClient,
    const void *packet)
{
    union {
        unsigned char bytes[0x10];
        unsigned int words[4];
    } copy;
    unsigned char *player;
    unsigned int guardedState = 0;
    int accept = 0;

    (void)unused0;
    (void)unused1;
    (void)unusedSourceClient;
    memCopy_Metropolis(copy.bytes, packet, 0x10);
    player = (unsigned char *)g_vaPlayerStructArray_Metropolis[
        copy.bytes[0x0D] & 0x0Fu];
    if (player != 0) {
        unsigned char *field = player + 0x19E4;
        unsigned int marker = *field;

        if (marker != 0) {
            union {
                unsigned char bytes[8];
                unsigned int words[2];
            } gathered;
            unsigned int address = (unsigned int)(uintptr_t)field;
            unsigned int row = (address - marker) & 7u;
            unsigned int key;
            int index;

            for (index = 0; index < 8; ++index) {
                gathered.bytes[index] = g_obfStoreA[
                    (((row + index * 5u) & 7u) * 255u) + marker + 1u];
            }
            key = gathered.words[0] ^ address;
            guardedState = gathered.words[1] ^ key;
        }
    }
    if (player != 0 && guardedState != 0x92u) {
        unsigned char *netPlayer = *(unsigned char **)(player + 0x2558);

        if (netPlayer != 0 && *(void **)(netPlayer + 4) != 0)
            accept = 1;
    }
    if (accept)
        playerApplyFeedbackPacket_Metropolis(player, copy.bytes);
    return 0x10;
}
