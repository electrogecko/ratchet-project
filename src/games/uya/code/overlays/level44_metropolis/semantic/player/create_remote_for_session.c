/* Remote player construction for a network session (Task 13, semantic
 * reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void playerSkinInitVariantClassData_Metropolis(void);
extern void playerInstallBaseVtable_Metropolis(unsigned char *p);
extern void *vaMobyCreateFunc_Metropolis(int oClass, int flags);
extern void mobySpawnInitFromSource_Metropolis(void *moby, void *src);
extern void oClass1935CreateForPlayer_Metropolis(unsigned char *p);
extern void mobyRegisterTrackedMoby_Metropolis(void *moby, int index);
extern void drInitVars_Metropolis(void *dst, const float *pos, int nowTicks);
extern void matrixFromEuler3x3_Metropolis(float *dst, const float *euler);
extern void matrixFromEuler4x4_Metropolis(float *dst, const float *euler);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(void *moby);
extern void memCopy_Metropolis(void *dst, const void *src, int bytes);
extern void metropolisRecoveredDirectCall_00456b30(float *dst, const float *pos,
                                                   void *ctx, float yaw,
                                                   float pitch);
extern void vecFromSphericalAngles_Metropolis(float *dst, float radius, float a,
                                              float b);
extern void vaEquipWeaponFunc_Metropolis(unsigned char *field, int slot);
extern void playerBuildMovementSpaceVector_Metropolis(unsigned char *p, float *dst,
                                                      int mode, float a, float b,
                                                      float c);
extern void mobyAnimBlendToSequence_Metropolis(void *moby, int seq, int mode,
                                               int frames);
extern void metropolisRecoveredDirectCall_001206f4(void *dst, const void *src);

extern unsigned char g_obfStoreA[];       /* 0x3b6fe0 -- stride 255, mod 510 */
extern unsigned char g_obfStoreB[];       /* 0x3a1200 -- stride 209, mod 418 */
extern unsigned int g_obfClock;           /* 0x248048 */
extern unsigned char *g_matchConfig;      /* *(0x2417c0) */
extern unsigned char g_weaponClasses[];   /* 0x3ba090 */
extern unsigned char g_characterTable[];  /* 0x3b9f50, 112 bytes per character */
extern const int g_skinOClass[];          /* 0x39d6f0 */
extern void *g_playerVtable;              /* 0x39e2a8 */
extern unsigned char *g_playerRoster[];   /* 0x2496a0 */
extern int g_replSlotA[3][8];             /* 0x1a5a50 */
extern int g_replSlotB[3][8];             /* 0x1a5ab0 */
extern int g_replSlotC[3][8];             /* 0x1a5b10 */
extern unsigned char g_drContexts[];      /* 0x246330, 40 bytes per player */

#define PLAYER_BASE   0x30d0c0
#define PLAYER_STRIDE 19904

#define P_TRANSFORM     0x0020
#define P_POSITION      0x00A0
#define P_TILT          0x00B0
#define P_SPACE_VEC     0x00E0   /* p + 224 */
#define P_TUNE_A        0x01E0
#define P_TUNE_B        0x01E4
#define P_TUNE_C        0x01F4
#define P_SPACE_KIND    0x1310
#define P_AIM_ANGLE     0x1200   /* p + 4608 */
#define P_AIM_YAW       0x11E0   /* p + 4576 */
#define P_HISTORY       0x11A0   /* p + 4512 */
#define P_HIST_VEC      0x1290   /* p + 4752 */
#define P_HIST_FLAG     0x12CC   /* p + 4812 */
#define P_HIST_INDEX    0x12D8   /* p + 4824 */
#define P_STATE_MARKER  0x19E4
#define P_GUARDED_AMMO  0x1A52
#define P_OWNED_MASK    0x1A40
#define P_AIM_BASIS     0x23C0   /* p + 9152 */
#define P_TILT_COPY     0x23B0   /* p + 9136 */
#define P_CHAR_INDEX    0x251A
#define P_TUNE_SRC      0x2520
#define P_MOBY          0x2524
#define P_LINK          0x2530
#define P_PLAYER_INDEX  0x2544
#define P_HIT_FILTER    0x2548
#define P_SPAWN_FLOAT   0x2476   /* obfuscated FLOAT -- store A, 255, step 5 */
#define P_SPAWN_FLOAT_2 0x2554   /* second obfuscated FLOAT, same parameters */
#define P_INIT_LATCH    0x255F
#define P_NET_RECORD    0x2558
#define P_STALL_BITS    0x4D84

static void encodeStep5(unsigned char *store, int stride, int modulus,
                        unsigned char *field, unsigned int value)
{
    unsigned char buf[8];
    unsigned int address = (unsigned int)(field - (unsigned char *)0);
    unsigned int marker;
    unsigned int key;
    unsigned int row;
    int i;
    int step;

    if (*field == 0) {
        *field = ++store[0];
    } else {
        unsigned char old = *field;
        *field = store[1];
        store[1] = old;
    }
    marker = *field;
    key = *(unsigned int *)&store[((address * g_obfClock) % modulus) * 4];
    *(unsigned int *)&buf[0] = address ^ key;
    *(unsigned int *)&buf[4] = value ^ key;

    row = (address - marker) & 7;
    for (i = 0, step = 0; step < 40; i++, step += 5) {
        store[((row + step) & 7) * stride + marker + 1] = buf[i];
    }
}

static unsigned int decodeStep5(const unsigned char *store, int stride,
                                const unsigned char *field)
{
    unsigned char buf[8];
    unsigned int marker = *field;
    unsigned int row;
    unsigned int key;
    int i;
    int step;

    if (marker == 0) {
        return 0;
    }
    row = ((unsigned int)(field - (const unsigned char *)0) - marker) & 7;
    for (i = 0, step = 0; step < 40; i++, step += 5) {
        buf[i] = store[((row + step) & 7) * stride + marker + 1];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    return *(unsigned int *)&buf[4] ^ key;
}

static void encodeB3Div(unsigned char *field, unsigned short value)
{
    unsigned char buf[8];
    unsigned int address = (unsigned int)(field - (unsigned char *)0);
    unsigned int marker;
    unsigned int key;
    unsigned int raw;
    unsigned int row;
    int i;
    int step;

    if (*field == 0) {
        *field = ++g_obfStoreB[0];
    } else {
        unsigned char old = *field;
        *field = g_obfStoreB[1];
        g_obfStoreB[1] = old;
    }
    marker = *field;
    raw = ((unsigned int)value << 16) | ((unsigned int)value & 0xFFFF);
    key = *(unsigned int *)&g_obfStoreB[((address * g_obfClock) % 418) * 4];
    *(unsigned int *)&buf[0] = address ^ key;
    *(unsigned int *)&buf[4] = raw ^ key;

    row = (address - marker) & 7;
    for (i = 0, step = 0; step < 24; i++, step += 3) {
        g_obfStoreB[((row + step) & 7) * 209 + marker + 1] = buf[i];
    }
}

/* playerCreateRemoteForSession  588 instructions
 * contract : (unsigned char *session) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Builds a remote player in place: computes its struct address from the index, installs
 * the vtable, spawns and dresses the moby, seeds the obfuscated fields, and wires the
 * replication tables.
 *
 * ## THE PLAYER ARRAY IS A FIXED TABLE AT 0x30d0c0, STRIDE 19904
 *
 * `p = 0x30d0c0 + record->+0x54 * 19904`. Players are never allocated -- the index *is*
 * the address. That pins the struct size at 19904 bytes (0x4DC0), which is consistent
 * with every offset seen in this cluster (the largest so far is `+0x4d84`).
 *
 * ## `+0x2520` IS `0x3b9f50 + characterIndex * 112`
 *
 * The movement-tuning block that `playerUpdateMovementTuning` (batch 40) reads three
 * floats out of is a per-character row in a fixed table, selected by `record->+0x3c`.
 * That closes the question of where the tuning comes from.
 *
 * ## The two obfuscated FLOAT fields are written here
 *
 * `+0x2476` and `+0x2554` are both encoded from `record->+0x44`, a float, with the
 * step-5 non-divide parameters and **no halfword duplication** -- the raw 32 bits go in.
 * `playerCanEnterRequestedState` (batch 42) reads `+0x2476` back with `lwc1`.
 *
 * Producer and consumer now both read, and the scheme's type-agnosticism is confirmed
 * from the writing side: a float field is encoded exactly like an integer one, minus the
 * duplication that only the divide-layer fields use.
 *
 * ## The primary state marker is seeded to zero by omission
 *
 * The final encode of `+0x19e4` stores the **bare key** into `buf[4..7]`, so the field
 * decodes to 0. No `xori`, no duplication -- the same shape the original writer used, and
 * the reason "freshly created" and "state 0" coincide.
 *
 * ## Three parallel replication tables, written from the record
 *
 * `0x1a5a50`, `0x1a5ab0`, `0x1a5b10`, row stride 32, indexed `[i][playerIndex]`, from
 * `record->+0x58/+0x64/+0x70 + i*4`. Identical layout and direction to
 * `playerApplyReplicatedGuberState` (batch 29) -- so creation and per-frame sync use the
 * same tables the same way.
 *
 * ## The moby's palette is packed into one byte with three operations
 *
 * `(b126 | 0x80) & 0x8f | (config->+0xd0 << 4)`. Set bit 7, clear bits 4..6, then OR the
 * palette index into that nibble. Reading it as a plain assignment loses bit 7.
 *
 * ## The hit filter selects one of two mutually exclusive moby bits
 *
 * `+0x2548 == 0` sets `moby->+0xbe` bit 4 and clears bit 3; `== 1` sets bit 3 and clears
 * bit 4; anything else leaves both. Two `ori`/`andi` pairs, so the exclusivity is
 * explicit rather than a mask assignment.
 *
 * ## The character index is multiplied three times for three adjacent fields
 *
 * `+0x1f4`, `+0x1e0`, `+0x1e4` each get their own `mult idx, 112`, and the results are
 * taken from `+0x10`, `+0x14`, `+0x18` of the same row. Three multiplies where one
 * pointer would do -- and the destinations are *not* in source order.
 */
void playerCreateRemoteForSession_Metropolis(unsigned char *session)
{
    unsigned char *record = *(unsigned char **)(session + 4);
    unsigned char *p;
    unsigned char *moby;
    unsigned char *chars;
    int index;
    int i;

    playerSkinInitVariantClassData_Metropolis();

    index = *(int *)(record + 84);
    p = (unsigned char *)PLAYER_BASE + index * PLAYER_STRIDE;
    playerInstallBaseVtable_Metropolis(p);
    *(void **)(p + 0x14) = &g_playerVtable;

    moby = (unsigned char *)vaMobyCreateFunc_Metropolis(
        g_skinOClass[*(short *)(g_matchConfig + index * 2 + 192)], 128);
    mobySpawnInitFromSource_Metropolis(moby, 0);
    moby[126] = (unsigned char)(((moby[126] | 0x80) & 0x8F)
                                | (*(short *)(g_matchConfig + index * 2 + 208)
                                   << 4));

    {
        float pos[4];

        pos[0] = *(const float *)(record + 16);
        pos[1] = *(const float *)(record + 20);
        pos[2] = *(const float *)(record + 24);
        pos[3] = 0.0f;
        (*(void (**)(unsigned char *, void *, void *, float *))(
            *(unsigned char **)(p + 0x14) + 36))(p, moby, record, pos);
    }

    p[P_INIT_LATCH] = 255;
    p[P_CHAR_INDEX] = record[60];
    *(unsigned char **)(p + P_TUNE_SRC) = g_characterTable + record[60] * 112;
    *(int *)p = *(const int *)(record + 56);
    *(int *)(p + P_HIT_FILTER) = *(const int *)(record + 64);

    encodeStep5(g_obfStoreA, 255, 510, p + P_SPAWN_FLOAT,
                *(const unsigned int *)(record + 68));
    encodeStep5(g_obfStoreA, 255, 510, p + P_SPAWN_FLOAT_2,
                *(const unsigned int *)(record + 68));

    for (i = 0; i < 3; i++) {
        g_replSlotA[i][index] = *(const int *)(record + 88 + i * 4);
        g_replSlotB[i][index] = *(const int *)(record + 100 + i * 4);
        g_replSlotC[i][index] = *(const int *)(record + 112 + i * 4);
    }

    metropolisRecoveredDirectCall_001206f4(session + 432,
                                           g_matchConfig + index * 16);
    oClass1935CreateForPlayer_Metropolis(p);

    *(int *)(p + P_STALL_BITS) = 0;
    moby = *(unsigned char **)(p + P_MOBY);
    if (moby == 0) {
        return;
    }
    {
        unsigned char *sub = *(unsigned char **)(moby + 104);

        *(void **)sub = sub + 48;
        *(unsigned int *)(sub + 48) = decodeStep5(g_obfStoreA, 255,
                                                  p + P_SPAWN_FLOAT);
        *(short *)(sub + 52) = 15;
        *(float *)(sub + 64) = 0.65000004f;
        sub[56] = (unsigned char)*(int *)(p + P_HIT_FILTER);
        sub[62] = 1;
        *(unsigned char **)(sub + 112) = p;
    }

    *(unsigned short *)(moby + 52) |= 0x1020;
    *(unsigned short *)(moby + 52) |= 0x46;
    moby[126] |= 2;
    (*(unsigned char **)(moby + 36))[70] = 5;
    moby[98] = 0;

    *(long long *)(moby + 16) = *(long long *)(p + P_POSITION);
    *(long long *)(moby + 24) = *(long long *)(p + P_POSITION + 8);
    *(long long *)(moby + 240) = *(long long *)(p + P_TILT);
    *(long long *)(moby + 248) = *(long long *)(p + P_TILT + 8);
    mobyRefreshTransformBoundsAndGrid_Metropolis(moby);

    chars = g_characterTable;
    *(float *)(p + P_TUNE_C) =
        *(const float *)(chars + p[P_CHAR_INDEX] * 112 + 16);
    *(float *)(p + P_TUNE_A) =
        *(const float *)(chars + p[P_CHAR_INDEX] * 112 + 20);
    *(float *)(p + P_TUNE_B) =
        *(const float *)(chars + p[P_CHAR_INDEX] * 112 + 24);

    mobyRegisterTrackedMoby_Metropolis(moby, *(int *)(p + P_PLAYER_INDEX));

    if (*(int *)(p + P_HIT_FILTER) == 0) {
        moby[190] |= 0x10;
        moby[190] &= 0xF7;
    } else if (*(int *)(p + P_HIT_FILTER) == 1) {
        moby[190] |= 0x08;
        moby[190] &= 0xEF;
    }

    g_playerRoster[index] = p;
    *(unsigned char **)(p + P_NET_RECORD) = session;

    {
        float pos[4];

        pos[0] = *(const float *)record;
        pos[1] = *(const float *)(record + 4);
        pos[2] = *(const float *)(record + 8);
        drInitVars_Metropolis(session + 16, pos,
                              *(int *)(record + 28));
        *(void **)(session + 256) = g_drContexts + p[P_CHAR_INDEX] * 40;
    }

    *(long long *)(*(unsigned char **)(p + P_LINK) + 16) =
        *(long long *)(p + P_TILT);
    *(long long *)(*(unsigned char **)(p + P_LINK) + 24) =
        *(long long *)(p + P_TILT + 8);
    *(long long *)(p + P_TILT_COPY) = *(long long *)(p + P_TILT);
    *(long long *)(p + P_TILT_COPY + 8) = *(long long *)(p + P_TILT + 8);

    matrixFromEuler3x3_Metropolis(
        (float *)(*(unsigned char **)(p + P_LINK) + 896),
        (const float *)(p + P_TILT));
    matrixFromEuler4x4_Metropolis((float *)(p + P_TRANSFORM),
                                  (const float *)(p + P_TILT));
    matrixFromEuler3x3_Metropolis(
        (float *)(*(unsigned char **)(p + P_MOBY) + 192),
        (const float *)(p + P_TILT));

    *(int *)(p + P_AIM_ANGLE) = 0;
    *(float *)(p + P_AIM_YAW) = *(float *)(p + 184);
    *(long long *)(p + P_HIST_VEC) = *(long long *)(p + P_TRANSFORM);
    *(long long *)(p + P_HIST_VEC + 8) = *(long long *)(p + P_TRANSFORM + 8);
    playerBuildMovementSpaceVector_Metropolis(p, (float *)(p + P_SPACE_VEC), 1,
                                              *(float *)(p + P_AIM_ANGLE),
                                              *(float *)(p + P_AIM_ANGLE),
                                              0.69999999f);

    memCopy_Metropolis(p + P_AIM_BASIS,
                       *(unsigned char **)(p + P_LINK) + 896, 48);
    metropolisRecoveredDirectCall_00456b30((float *)(p + P_HISTORY),
                                           (const float *)(p + P_POSITION),
                                           *(void **)(p + 1060),
                                           *(float *)(p + 184),
                                           *(float *)(p + P_AIM_ANGLE));

    vecFromSphericalAngles_Metropolis((float *)(p + P_HIST_VEC), 1.0f,
                                      *(float *)(p + P_AIM_YAW),
                                      -*(float *)(p + P_AIM_ANGLE));
    *(int *)(p + P_HIST_FLAG) = 0;
    *(int *)(p + P_HIST_INDEX) = *(int *)(p + P_PLAYER_INDEX);

    vaEquipWeaponFunc_Metropolis(p + P_OWNED_MASK, 1);
    encodeB3Div(p + P_GUARDED_AMMO + 1,
                *(const unsigned short *)(g_weaponClasses + 158));
    encodeStep5(g_obfStoreA, 255, 510, p + P_STATE_MARKER, 0);

    mobyAnimBlendToSequence_Metropolis(*(void **)(p + P_MOBY), 0, 0, -1);
}
