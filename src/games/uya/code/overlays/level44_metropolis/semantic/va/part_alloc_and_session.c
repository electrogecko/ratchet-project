/* Particle slot allocator, session entry, weapon equip check, follow-particle, GIF packet
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void vaDeletePart_Metropolis(void *part);
extern void vecCopy4_Metropolis(void *dst, const void *src);
extern void playerSkinInitVariantClassData_Metropolis(void);
extern void guberObjectSetLocalHostAndCreateDeferredMasters_Metropolis(unsigned int a,
                                                                       unsigned int b);
extern void playerCreateLocalForSlot_Metropolis(int slot);
extern void vehicleWeaponNetEventInitPool_Metropolis(void);
extern void swingshotOrbRefreshTracking_Metropolis(void);
extern void uiRegisterHudCallbackSlot_Metropolis(void *a, void *fn, int c);
extern void uiRenderMissionDefHudCallback_Metropolis(void);
extern void weaponClassApplyOverrideTableIfValid_Metropolis(void);
extern void playerMoveWeaponToFrontOfQuickSelectOrder_Metropolis(void *player);

extern unsigned char vaPlayerObfuscateWeaponAddr_Metropolis[];  /* store B body, 0x3a1201 */
extern unsigned char g_partSlotBitmap[];   /* 0x292780, one bit per slot */
extern unsigned char *g_partArrayBase;     /* 0x248808 */
extern int g_partAllocCursor;              /* 0x24880c */
extern int g_partHighWater;                /* 0x248810 */
extern int g_partLiveCount;                /* 0x248814 */
extern int *g_activePlayerCount;           /* *(int **)0x2412a0 */
extern int g_currentMode;                  /* 0x2412a8 */
extern unsigned int g_partType3eStash;     /* 0x243688 */
extern unsigned int *g_gifPacketCursor;    /* 0x249150 */
extern unsigned char g_playerControlOpts[];/* 0x1a5a34, one byte per player index */

#define PART_SLOTS      0x800
#define PART_SIZE       0x40
#define STORE_B_STRIDE  209

/* vaAllocPart  60 instructions
 * contract : (int partType) -> void *
 * confidence: high
 * matchable: NO -- mechanical retail classes: MMI:pmaxw,trapping-arithmetic:add,trapping-arithmetic:addi,trapping-arithmetic:sub; evidence: Trapping arithmetic — NO; `pmaxw` and `pminw` — NO
 * risks    : none
 *
 * A bitmap allocator over 2048 fixed 64-byte slots.
 *
 * ## THE FREE SCAN ONLY RUNS WHEN THE CURSOR HAS CAUGHT UP TO THE HIGH-WATER MARK
 *
 * `if (cursor - highWater < 1)` gates the whole bit search. Below the high-water mark the
 * next slot is simply `cursor + 1` -- so allocation is O(1) while the pool is growing and
 * only degrades to a scan once it has been fully touched once.
 *
 * ## The scan restarts at a byte boundary, losing up to seven slots
 *
 * `uVar2 = (cursor + 1) >> 3; uVar6 = uVar2 << 3;` rounds the resume point **down** to a
 * multiple of eight and then walks bits from there. Slots between the true cursor and that
 * boundary are re-tested, not skipped -- so the scan can return a slot *behind* the cursor.
 *
 * ## `pmaxw` again, tracking the high-water mark
 *
 * `special2(highWater, cursor, 3, 8)` is the same MMI parallel-max as the `vaFastDecTime`
 * family. Here it is `highWater = max(highWater, cursor)`, which never shrinks -- so the
 * allocator's fast path narrows permanently as the pool is used.
 *
 * ## The slot is zeroed as eight doublewords AFTER the cursor is advanced
 *
 * Sixteen words cleared through a `undefined8 *`, then the type byte written over the first.
 * The cursor update sits between the pointer computation and the clear.
 *
 * ## Exhaustion is `cursor - 0x800 >= 0`, tested before anything else
 *
 * A full pool returns null without touching the bitmap. The scan loop has the same bound, so
 * a scan that reaches the end falls out with `uVar6 == 0x800` and allocates slot 2048 --
 * one past the array. That is reachable only if every bit is set, which the entry test
 * already rejects for the *cursor*, not for the bitmap.
 */
void *vaAllocPart_Metropolis(int partType)
{
    unsigned char *base = g_partArrayBase;
    unsigned long long *slot;
    unsigned int next;
    unsigned int byteIndex;
    unsigned char mask;
    int i;

    if (g_partAllocCursor - PART_SLOTS >= 0) {
        return 0;
    }
    g_partSlotBitmap[g_partAllocCursor >> 3] |=
        (unsigned char)(1 << (g_partAllocCursor & 7));

    next = g_partAllocCursor + 1;
    if (g_partAllocCursor - g_partHighWater < 1) {
        byteIndex = next >> 3;
        next = byteIndex << 3;
        while ((int)(next - PART_SLOTS) < 0) {
            mask = 1;
            do {
                if ((g_partSlotBitmap[byteIndex] & mask) == 0) {
                    goto found;
                }
                mask <<= 1;
                next++;
            } while (mask != 0);
            byteIndex++;
        }
    }

found:
    if (g_partHighWater < g_partAllocCursor) {
        g_partHighWater = g_partAllocCursor;      /* pmaxw */
    }
    g_partLiveCount++;
    slot = (unsigned long long *)(g_partAllocCursor * PART_SIZE + (int)base);
    g_partAllocCursor = next;

    for (i = 0; i < 8; i++) {
        slot[i] = 0;
    }
    *(char *)slot = (char)partType;
    return slot;
}

/* vaEnterNetworkedGameplaySystems  47 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Brings a match up: skins, guber host, one local player per slot, then five subsystems.
 *
 * ## THE EIGHT-BYTE CLEAR WALKS BACKWARDS, AND IT IS `g_playerControlOpts`
 *
 *     p = &DAT_001a5a3b; i = 7;
 *     do { *p = 0; i--; p--; } while (-1 < i);
 *
 * Eight iterations from `0x1a5a3b` **down** to `0x1a5a34` -- exactly the per-player
 * control-options array `playerTryHandleWeaponFireInput` indexes by player index (batch 57).
 * That independently confirms both its base and its length: eight players, one byte each.
 *
 * A descending pointer with an ascending-looking `i` is worth preserving as written; the
 * natural forward loop produces different addressing.
 *
 * ## The weapon override table is applied HERE, once per match entry
 *
 * `weaponClassApplyOverrideTableIfValid()` -- the CRC-gated stat patcher from batch 62. So
 * the anti-tamper check runs at match start, not at boot, and the stock stats stand for the
 * whole match if it fails.
 *
 * ## The HUD callback is registered with a null first argument
 *
 * `uiRegisterHudCallbackSlot(0, uiRenderMissionDefHudCallback, 0)` -- the slot is chosen by
 * the callee, not passed in.
 *
 * ## The last statement stores a code address into a global
 *
 * `_DAT_00240770 = &LAB_003f9698` -- a label, not a named function, so the target is inside
 * some routine rather than at its entry. Presumably a resume point.
 */
void vaEnterNetworkedGameplaySystems_Metropolis(void)
{
    unsigned char *p;
    int i;

    playerSkinInitVariantClassData_Metropolis();
    guberObjectSetLocalHostAndCreateDeferredMasters_Metropolis(*(unsigned int *)0x1A5E58,
                                                               *(unsigned int *)0x1A5FBC);

    for (i = 0; i < *g_activePlayerCount; i++) {
        playerCreateLocalForSlot_Metropolis(i);
    }

    p = &g_playerControlOpts[7];
    i = 7;
    do {
        *p = 0;
        i--;
        p--;
    } while (i > -1);

    vehicleWeaponNetEventInitPool_Metropolis();
    swingshotOrbRefreshTracking_Metropolis();
    uiRegisterHudCallbackSlot_Metropolis(0, uiRenderMissionDefHudCallback_Metropolis, 0);
    *(unsigned char *)0x1A5FB9 = 0;
    weaponClassApplyOverrideTableIfValid_Metropolis();
    *(void **)0x240770 = (void *)0x3F9698;
}

/* vaEquipWeaponFunc  57 instructions
 * contract : (unsigned char *context, unsigned int weaponBit) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## IT RETURNS "DOES THE PLAYER OWN IT", AND ONLY REORDERS IF SO
 *
 * The held-weapon mask at `+0x1a40` is decoded, bit `weaponBit` tested, and
 * `playerMoveWeaponToFrontOfQuickSelectOrder` runs **only on a hit**. So this is a query with
 * a side effect on success -- a caller that just wants to know cannot avoid the reorder.
 *
 * ## The player is reached through `context->+0x368`, as in the inventory grant
 *
 * The same indirection `weaponEnsureGrantedWeaponInventorySlot` uses. So both take a wrapper
 * object rather than the player itself.
 *
 * ## The decoded mask is narrowed to a signed short before the bit test
 *
 * `(short)uStack_1c` then `>> (bit & 0x1f)` on the sign-extended value -- so bit 15 tests as
 * set for every bit index above 15. Sixteen weapons is the real bound.
 */
int vaEquipWeaponFunc_Metropolis(unsigned char *context, unsigned int weaponBit)
{
    unsigned char *player = *(unsigned char **)(context + 0x368);
    unsigned char *field = player + 0x1A40;
    unsigned char buf[8];
    unsigned int marker = *field;
    unsigned int key;
    unsigned int value;
    unsigned int hi;
    short mask = 0;
    int i;
    int step;

    if (marker != 0) {
        unsigned int row = ((unsigned int)(field - (unsigned char *)0) - marker) & 7;

        for (i = 0, step = 0; step < 24; i++, step += 3) {
            buf[i] = vaPlayerObfuscateWeaponAddr_Metropolis[((row + step) & 7)
                                                            * STORE_B_STRIDE + marker];
        }
        key = *(unsigned int *)&buf[0]
              ^ (unsigned int)(field - (unsigned char *)0);
        value = *(unsigned int *)&buf[4] ^ key;
        hi = value >> 16;
        mask = (short)(hi / (((value ^ hi) << 16) + 1));
    }

    if ((((int)mask >> (weaponBit & 0x1F)) & 1) == 0) {
        return 0;
    }
    playerMoveWeaponToFrontOfQuickSelectOrder_Metropolis(
        *(void **)(context + 0x368));
    return 1;
}

/* vaPartType3eUpdateFollowOffsetFade  59 instructions
 * contract : (unsigned char *part) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * A particle that follows another object at a fixed offset while fading.
 *
 * ## ANOTHER ADDRESS-OF GUARD THAT CANNOT BE FALSE
 *
 * `if ((short *)((int)part + 0x20) != 0)` -- the address of a field, tested against null. The
 * whole body is inside it. The same shape as `vaPartType78UpdateCallback`, so it is a habit
 * in this file rather than a one-off typo.
 *
 * ## THE MODE-7 STASH IS A SINGLE GLOBAL SHARED BY EVERY PARTICLE OF THIS TYPE
 *
 *     if (mode == 7) { stash = part->+0xc; part->+0xc = 0; }
 *     else           { part->+0xc = stash; }
 *
 * One global, many particles. With two or more type-3e particles alive during a mode-7
 * freeze, the last one to run overwrites the stash and every particle restores *its* value on
 * exit. Reproduce as written -- it is a real aliasing bug, not a reconstruction artefact.
 *
 * ## The follow mode is a byte with three values and only two do anything
 *
 * `+0x22 == 1` skips the whole fade and offset block; `== 2` copies the target's position
 * plus a per-particle offset; anything else falls through to the fade with no position
 * update. So mode 1 is "frozen" and the default is "fade in place".
 *
 * ## The alpha step is the halfword at `+0x20`, and expiry is `<= 0`
 *
 * `alpha = (colour >> 24) - step`, deleted when that reaches zero or below -- so the particle
 * dies on alpha, not on a timer, like `vaPartType46UpdateFadeAlpha`.
 *
 * ## A vector copied onto itself
 *
 * `vecCopy4(part + 0x10, part + 0x10)` -- same source and destination. Dead, and emitted.
 */
void vaPartType3eUpdateFollowOffsetFade_Metropolis(unsigned char *part)
{
    unsigned int color;
    int alpha;

    if ((short *)(part + 0x20) == 0) {
        return;
    }

    if (g_currentMode == 7) {
        g_partType3eStash = *(unsigned int *)(part + 0x0C);
        *(unsigned int *)(part + 0x0C) = 0;
    } else {
        *(unsigned int *)(part + 0x0C) = g_partType3eStash;
    }

    if ((char)part[0x22] != 1) {
        if ((char)part[0x22] == 2) {
            unsigned char *target = *(unsigned char **)(part + 0x24);

            *(float *)(part + 0x10) =
                *(float *)(target + 0x10) + *(float *)(part + 0x30);
            *(float *)(part + 0x14) =
                *(float *)(target + 0x14) + *(float *)(part + 0x34);
            *(float *)(part + 0x18) =
                *(float *)(target + 0x18) + *(float *)(part + 0x38);
        }
        color = *(unsigned int *)(part + 4);
        alpha = ((int)color >> 24) - *(short *)(part + 0x20);
        if (alpha < 1) {
            vaDeletePart_Metropolis(part);
            return;
        }
        *(unsigned int *)(part + 4) = (color & 0xFFFFFF) | (unsigned int)(alpha << 24);
    }

    if ((char)part[0x23] != 0) {
        vecCopy4_Metropolis(part + 0x10, part + 0x10);
    }
}

/* vaVU0_addGSRegister  45 instructions
 * contract : (unsigned int regId, unsigned long long value) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Appends a twelve-word GIF packet that writes one GS register.
 *
 * ## THE PACKET IS TWELVE WORDS FOR ONE REGISTER WRITE
 *
 * Two GIF tags (`0x10000002` and `0x50000002`), a `0x10000000`/`0xe` A+D descriptor, then the
 * 64-bit value and the register id. Nine of the twelve words are fixed. The cursor advances
 * by 12 with no bound check -- the same unbounded staging as `vaLoadPalToGs`, which shares
 * the `0x249150` cursor.
 *
 * ## The value is written as one doubleword and the id as a word
 *
 * `*(unsigned long long *)(cursor + 8) = value` then `cursor[10] = regId`, so the id lands in
 * the low word of the *next* quadword and `cursor[11]` is padded to zero.
 */
void vaVU0_addGSRegister_Metropolis(unsigned int regId, unsigned long long value)
{
    unsigned int *p = g_gifPacketCursor;

    p[0] = 0x10000002;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x50000002;
    p[4] = 0x8001;
    p[5] = 0x10000000;
    p[6] = 0x0E;
    p[7] = 0;
    *(unsigned long long *)(p + 8) = value;
    p[10] = regId;
    p[11] = 0;
    g_gifPacketCursor = p + 12;
}
