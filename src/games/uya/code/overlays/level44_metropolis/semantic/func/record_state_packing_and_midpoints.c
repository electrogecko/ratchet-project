/* Unnamed record-state, packed-byte, and midpoint helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern short g_trackState_Metropolis;                                   /* 0x22580c */
extern unsigned char g_trackGlobalRecord_Metropolis[];                  /* 0x2257e0 */

/* func_00487A08  19 instructions
 * contract : (handle,slot) -> void; publish a handle and advance state one to four, optionally mirroring readiness globally
 * confidence: high -- pointer sign extension, handle store, state transition, ready test, and global halfword are proven
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void func_00487A08(int handle, unsigned char *slot)
{
    short oldState;

    if (slot == 0)
        return;
    *(int *)(slot + 0x00) = handle;
    if (handle == 0) {
        *(short *)(slot + 0x0A) = 0;
        return;
    }
    oldState = *(short *)(slot + 0x0A);
    if (oldState == 1) {
        *(short *)(slot + 0x0A) = 4;
        if (*(short *)(slot + 0x10) != 0)
            g_trackState_Metropolis = oldState;
    }
}

/* func_00487A58  21 instructions
 * contract : (result,slot) -> void; retain only negative results and advance ready state nine to four
 * confidence: high -- branch-likely store annulment, state transition, ready test, and global value are proven
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void func_00487A58(int result, unsigned char *slot)
{
    if (slot == 0)
        return;
    if (result < 0)
        *(int *)(slot + 0x00) = result;
    if (result == 0) {
        *(short *)(slot + 0x0A) = 0;
    } else if (*(short *)(slot + 0x0A) == 9) {
        *(short *)(slot + 0x0A) = 4;
        if (*(short *)(slot + 0x10) != 0)
            g_trackState_Metropolis = 1;
    }
}

void func_00487AB0(int value, unsigned char *recordOrNull)
{
    if (recordOrNull == 0)
        return;
    *(int *)(recordOrNull + 0x00) = value;
    if (value == 0)
        *(short *)(recordOrNull + 0x0A) = 0;
    else if (*(short *)(recordOrNull + 0x0A) == 1)
        *(short *)(recordOrNull + 0x0A) = 8;
}

void func_00487AF0(int value, unsigned char *recordOrNull)
{
    if (recordOrNull == 0 || *(int *)(recordOrNull + 0x00) != -1)
        return;
    *(int *)(recordOrNull + 0x00) = value;
    if (value == 0)
        *(short *)(recordOrNull + 0x0A) = 7;
}

/* func_00487B48  27 instructions
 * contract : (value,slot) -> void; publish a slot value and arm the shared transfer record with its quarter count
 * confidence: high -- slot ready/state gates, shared stores, and signed division rounding are proven
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void func_00487B48(int value, unsigned char *slot)
{
    if (slot == 0)
        return;
    *(int *)(slot + 0x18) = value;
    if (*(short *)(slot + 0x10) != 0 &&
        *(short *)(g_trackGlobalRecord_Metropolis + 0x2C) == 1 && value != 0) {
        *(short *)(g_trackGlobalRecord_Metropolis + 0x2C) = 2;
        *(int *)(g_trackGlobalRecord_Metropolis + 0x30) = value;
        *(int *)(g_trackGlobalRecord_Metropolis + 0x34) = value / 4;
    }
}

static unsigned int funcReplaceHighByte(unsigned int word, int value)
{
    return (word & 0x00FFFFFFU) | ((unsigned int)value << 24);
}

void func_004C5C98(unsigned char *owner, int first, int second)
{
    unsigned int *words = *(unsigned int **)(owner + 0x0C);
    words[0] = funcReplaceHighByte(words[0], first);
    words[1] = funcReplaceHighByte(words[1], second);
}

void func_004C5CD8(unsigned char *owner, int first, int second)
{
    unsigned int *words = *(unsigned int **)(owner + 0x0C);
    words[2] = funcReplaceHighByte(words[2], first);
    words[3] = funcReplaceHighByte(words[3], second);
}

static void funcStorePairMidpoint(unsigned char *dst, const float *corners)
{
    *(float *)(dst + 0x10) = corners[0] + (corners[2] - corners[0]) * 0.5f;
    *(float *)(dst + 0x14) = corners[1] + (corners[3] - corners[1]) * 0.5f;
}

void func_004DC050(unsigned char *dst, const float *corners)
{
    funcStorePairMidpoint(dst, corners);
}

void func_004DCAF0(unsigned char *dst, const float *corners)
{
    funcStorePairMidpoint(dst, corners);
}

void func_004DF520(unsigned char *dst, const float *corners)
{
    funcStorePairMidpoint(dst, corners);
}
