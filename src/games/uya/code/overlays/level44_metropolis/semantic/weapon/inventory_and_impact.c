/* Quick-select inventory grant, held-oclass resolution, impact burst spawn
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void *vaMobyCreateFunc_Metropolis(int oClass, int pvarBytes);
extern void mobySetStateAndRememberPrevious_Metropolis(void *moby, int state, int prev);
extern void vecNormalizeToLength_Metropolis(float length, float *dst, const float *src);
extern int weaponPickupMapWeaponIdToHeldOClass_Metropolis(int weaponId);

extern unsigned char vaPlayerObfuscateWeaponAddr_Metropolis[]; /* store B body, 0x3a1201 */
extern unsigned char g_obfStoreB[];                            /* 0x3a1200 */
extern unsigned int vaGSFrame_Metropolis;                      /* 0x248048 */
extern unsigned char g_weaponTable[];                          /* 0x3ba090, 128-byte rows */

#define MOBY_POSITION    0x0010
#define MOBY_STATE       0x0020
#define MOBY_UPDATE_DIST 0x0030
#define MOBY_DRAW_DIST   0x0032
#define MOBY_OCLASS      0x00AA
#define MOBY_PVAR        0x0068

#define ROW_TRACKED      0x08    /* byte: is this weapon carried in the quick-select order */
#define CTX_PLAYER       0x0368
#define P_QUICK_ORDER    0x1A32  /* eight store-B markers, stride 1 */
#define QUICK_SLOTS      8

#define STORE_B_STRIDE   209
#define STORE_B_MODULUS  418     /* 2 * stride, as on every store */

static unsigned int decodeB3Div(const unsigned char *field)
{
    unsigned char buf[8];
    unsigned int marker = *field;
    unsigned int row;
    unsigned int key;
    unsigned int value;
    unsigned int hi;
    int i;
    int step;

    if (marker == 0) {
        return 0;
    }
    row = ((unsigned int)(field - (const unsigned char *)0) - marker) & 7;
    for (i = 0, step = 0; step < 24; i++, step += 3) {
        buf[i] = vaPlayerObfuscateWeaponAddr_Metropolis[((row + step) & 7) * STORE_B_STRIDE
                                                        + marker];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    value = *(unsigned int *)&buf[4] ^ key;
    hi = value >> 16;
    return hi / (((value ^ hi) << 16) + 1);
}

/* weaponEnsureGrantedWeaponInventorySlot  168 instructions
 * contract : (void *ownerContext, int weaponId) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Puts a granted weapon into the player's eight-slot quick-select order, if it is not there
 * already and the weapon is one that gets tracked.
 *
 * ## THIS FUNCTION NAMES THE OBFUSCATION CLOCK
 *
 * The writer key is
 * `store[((address * vaGSFrame_Metropolis) % 0x1a2) * 4]`. So the value I have been calling
 * `g_obfClock` at `0x248048` is **`vaGSFrame_Metropolis`, the graphics-synthesizer frame
 * counter**. That settles what batch 46 established behaviourally -- it is a running clock,
 * not a fixed salt -- and gives it its real identity.
 *
 * `0x1a2` is 418, which is `2 * 209`. The `2 x stride` modulus rule holds here too.
 *
 * ## It also confirms the store-B body base
 *
 * The gather indexes `(&vaPlayerObfuscateWeaponAddr_Metropolis)[(row & 7) * 0xd1 + marker]`,
 * and that symbol sits at `0x3a1201` -- one past `0x3a1200`. So the `+ 1` in the formula I
 * have been carrying is not an offset inside the row; it is the store's body starting one
 * byte after its counter. `0x3a1200` is `store[0]`, the marker counter, and the swap cell is
 * the byte at `0x3a1201`.
 *
 * ## Two scans of the same eight slots, for two different questions
 *
 * The first asks "is this weapon already here" and returns if so. The second asks "which
 * slot is empty" and writes there. Neither is fused with the other, so a full grant costs up
 * to sixteen decodes.
 *
 * ## The base pointer is reloaded every iteration because the decode clobbers its register
 *
 * `iVar9` holds `ownerContext->+0x368` at the top of the second loop and is then reused as
 * the gather's step counter. The loop tail reloads it from the context. That reload is not
 * redundant -- it is the register allocator running out.
 *
 * ## The empty-slot test decodes and then takes the low byte as a `char`
 *
 * `cVar4 = (char)uStack_1c` -- signed. A slot holding a weapon id above 127 would read as
 * non-zero either way, so the signedness does not change behaviour, but the comparison in
 * the first loop uses `weaponId & 0xff` unsigned. Two different widths on the same field.
 */
void weaponEnsureGrantedWeaponInventorySlot_Metropolis(void *ownerContext, int weaponId)
{
    unsigned char *field;
    unsigned char *player;
    unsigned char buf[8];
    unsigned int marker;
    unsigned int key;
    unsigned int row;
    int i;
    int step;

    if (g_weaponTable[weaponId * 128 + ROW_TRACKED] == 0) {
        return;
    }

    player = *(unsigned char **)((unsigned char *)ownerContext + CTX_PLAYER);
    field = player + P_QUICK_ORDER;
    for (i = 0; i < QUICK_SLOTS; i++) {
        if ((decodeB3Div(field) & 0xFF) == (unsigned int)(weaponId & 0xFF)) {
            return;
        }
        field++;
    }

    for (i = 0; i < QUICK_SLOTS; i++) {
        player = *(unsigned char **)((unsigned char *)ownerContext + CTX_PLAYER);
        field = player + P_QUICK_ORDER + i;

        if ((char)decodeB3Div(field) != 0) {
            continue;
        }

        /* claim a marker: bump the counter, or swap through the holding cell */
        if (*field == 0) {
            *field = ++g_obfStoreB[0];
        } else {
            unsigned char old = *field;

            *field = vaPlayerObfuscateWeaponAddr_Metropolis[0];
            vaPlayerObfuscateWeaponAddr_Metropolis[0] = old;
        }
        marker = *field;

        key = *(unsigned int *)&g_obfStoreB[
            (((unsigned int)(field - (unsigned char *)0) * vaGSFrame_Metropolis)
             % STORE_B_MODULUS) * 4];
        *(unsigned int *)&buf[4] =
            ((((unsigned int)(unsigned char)weaponId) << 16)
             | ((unsigned int)(unsigned char)weaponId)) ^ key;
        *(unsigned int *)&buf[0] =
            (unsigned int)(field - (unsigned char *)0) ^ key;

        row = ((unsigned int)(field - (unsigned char *)0) - marker) & 7;
        for (step = 0; step < 24; step += 3) {
            vaPlayerObfuscateWeaponAddr_Metropolis[((row + step) & 7) * STORE_B_STRIDE
                                                   + marker] = buf[step / 3];
        }
        return;
    }
}

/* weaponPickupResolveHeldOClassForPickup  74 instructions
 * contract : (unsigned char *moby) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## A BINARY SEARCH, NOT A JUMP TABLE
 *
 * Fourteen oclasses spread over `0x1aba`..`0x1f1e` -- far too sparse for a table, so GCC
 * emitted a comparison tree: split at `0x1ac1`, then `0x1abd`, then equality tests. The
 * nesting is load-bearing; flattening it to a `switch` would not reproduce the branch order.
 *
 * ## The last case is the only one that calls out
 *
 * `0x1f1e` reads a weapon id from `pvar->+0x80` and defers to
 * `weaponPickupMapWeaponIdToHeldOClass`. So `0x1f1e` is a *generic* pickup whose contents
 * are decided at runtime, and every other oclass is fixed at compile time.
 *
 * ## Two entries have no counterpart in the id maps
 *
 * `0x1abf` resolves to `0x10a5` here, and `0x1af2` to `0x1af3` -- the linked visual from
 * `weaponPickupCreateLinkedOClass1af3Visual`. Neither appears in
 * `weaponPickupMapWeaponIdToPickupOClass`. So this map is a superset of the weapon pickups:
 * it also covers the visual and the non-standard 0x1abf that
 * `weaponPickupIsStandardWeaponPickupOClass` excludes.
 */
int weaponPickupResolveHeldOClassForPickup_Metropolis(unsigned char *moby)
{
    short oClass = *(short *)(moby + MOBY_OCLASS);
    int held;

    if (oClass == 0x1AC0) {
        return 0x10A7;
    }
    if (oClass < 0x1AC1) {
        if (oClass == 0x1ABC) {
            return 0x1096;
        }
        if (oClass < 0x1ABD) {
            if (oClass == 0x1ABA) {
                return 0x108A;
            }
            held = -1;
            if (oClass == 0x1ABB) {
                held = 0x1089;
            }
            return held;
        }
        if (oClass == 0x1ABE) {
            return 0x10A4;
        }
        held = 0x1087;
        if (oClass > 0x1ABE) {
            held = 0x10A5;
        }
        return held;
    }
    if (oClass == 0x1B09) {
        return 0x1B0C;
    }
    if (oClass < 0x1B0A) {
        if (oClass == 0x1AC1) {
            return 0x1098;
        }
        held = -1;
        if (oClass == 0x1AF2) {
            held = 0x1AF3;
        }
        return held;
    }
    if (oClass == 0x1B0B) {
        return 0x1B0E;
    }
    held = 0x1B0D;
    if (oClass > 0x1B0A) {
        held = -1;
        if (oClass == 0x1F1E) {
            held = weaponPickupMapWeaponIdToHeldOClass_Metropolis(
                *(int *)(*(unsigned char **)(moby + MOBY_PVAR) + 0x80));
        }
    }
    return held;
}

/* weaponImpactBurstCreateOClass1c9e  89 instructions
 * contract : (const float *position, float a1, unsigned char a2, unsigned char a3,
 *             short t0, short t1, const float *direction,
 *             float f12, float f13, float f14, float f15) -> void *
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : eleven parameters recovered from read-before-write analysis; the ABI split is
 *            established but the source's declaration order is inferred from it
 *
 * ## FOUR FLOATS GOT FP REGISTERS HERE, TWO IN ONE SIBLING AND THREE IN ANOTHER
 *
 * `$f12`..`$f15` all carry floats, while `$a1` carries a fifth float as a raw word. Compare
 * `weaponRewardCreateChildEffect1b35` (two in FP registers) and `...1b1e` (three).
 *
 * So the count is **not fixed** -- some prefix of the float arguments gets FP registers and
 * the rest travel in the integer registers, and the size of that prefix varies with the
 * signature. Any caller reconstruction has to be derived per function, not from a rule.
 *
 * ## The direction argument switches which half of the pvar is written
 *
 * Null: four words at the head of the pvar are zeroed, `+0xae` takes `t1`, `+0xac` takes
 * `t0`, and the flag at `+0xbe` is cleared. Non-null: the direction is normalised into the
 * head instead, the flag is set, and `+0xae`/`+0xac` take the literals **0x69 and 100**
 * rather than the caller's shorts -- so the two arguments are ignored on that path and the
 * byte at `+0xbd` is cleared instead.
 *
 * Two arguments that only matter when a third is null. Worth stating: a caller passing a
 * direction need not supply meaningful `t0`/`t1`.
 *
 * ## The null-moby arm assigns null to a variable that is already null
 *
 * `if (moby == 0) { moby = 0; }` -- the emitted code has a branch to a `daddu $2,$0,$0`
 * rather than falling through to the shared return. Dead as written, still emitted.
 *
 * ## The state is set twice
 *
 * `moby->state = 0` by direct store, then `mobySetStateAndRememberPrevious(moby, 0, -1)` at
 * the end, which sets it again and records the previous. The direct store is what the
 * intervening pvar writes see.
 */
void *weaponImpactBurstCreateOClass1c9e_Metropolis(const float *position, float a1,
                                                   unsigned char a2, unsigned char a3,
                                                   short t0, short t1,
                                                   const float *direction,
                                                   float f12, float f13, float f14,
                                                   float f15)
{
    unsigned char *moby;
    unsigned char *pvar;

    moby = (unsigned char *)vaMobyCreateFunc_Metropolis(0x1C9E, 0xC0);
    if (moby == 0) {
        return 0;
    }

    moby[MOBY_UPDATE_DIST] = 0xFF;
    *(short *)(moby + MOBY_DRAW_DIST) = 0xFF;
    moby[MOBY_STATE] = 0;

    pvar = *(unsigned char **)(moby + MOBY_PVAR);
    *(long long *)(moby + MOBY_POSITION) = *(long long *)&position[0];
    *(long long *)(moby + MOBY_POSITION + 8) = *(long long *)&position[2];

    *(float *)(pvar + 160) = f12;
    *(float *)(pvar + 164) = f13;
    *(float *)(pvar + 180) = a1;
    *(float *)(pvar + 184) = f14;
    pvar[188] = a2;
    pvar[189] = a3;
    *(float *)(pvar + 168) = f15;

    if (direction == 0) {
        *(short *)(pvar + 174) = t1;
        *(float *)(pvar + 0) = 0.0f;
        *(float *)(pvar + 4) = 0.0f;
        *(float *)(pvar + 8) = 0.0f;
        *(float *)(pvar + 12) = 0.0f;
        *(short *)(pvar + 172) = t0;
        pvar[190] = 0;
    } else {
        vecNormalizeToLength_Metropolis(1.0f, (float *)pvar, direction);
        pvar[190] = 1;
        *(short *)(pvar + 174) = 0x69;
        *(short *)(pvar + 172) = 100;
        pvar[189] = 0;
    }

    mobySetStateAndRememberPrevious_Metropolis(moby, 0, -1);
    return moby;
}
