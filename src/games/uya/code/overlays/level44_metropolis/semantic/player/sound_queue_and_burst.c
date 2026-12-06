/* Player sound pattern queueing, move-to sequences and impact particle bursts
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void *effectOClass0307CreateAtDefaultAnchor_Metropolis(const float *pos,
                                                              int kind, float a,
                                                              float b);
extern float randomFloatRange_Metropolis(float lo, float hi);
extern float randomAngleRadians_Metropolis(void);
extern int randomIntMod_Metropolis(int m);
extern int randomIntRangeInclusive_Metropolis(int lo, int hi);
extern float vaFastCosf_Metropolis(float x);
extern float vaFastSinf_Metropolis(float x);
extern void vaPartType2dSpawnMoveFadeAlpha_Metropolis(const float *pos,
                                                      const float *z, int arg,
                                                      float a, float b);
extern void vaPartType23SpawnGroundProbeFade_Metropolis(const float *a,
                                                        const float *b, int kind,
                                                        int arg);

extern unsigned char g_playerSoundBlocks[];   /* 0x249a80 */
extern unsigned char g_obfStoreA[];           /* 0x3b6fe0 */

#define SOUND_BLOCK_BYTES 0x80
#define SOUND_SLOT_BYTES  0x10
#define SOUND_SLOTS       8

#define P_MARKER_A     0x19E4
#define P_POSITION     0x00A0
#define P_GROUND_Z     0x02C0
#define P_MOVE_TARGET  0x13C0
#define P_MOVE_SPEED   0x13CC
#define P_MOVE_STATE   0x13D4
#define P_MOVE_ARG_A   0x13D8
#define P_MOVE_ARG_B   0x13DC

#define STATE_MOVE_A 0x64
#define STATE_MOVE_B 0x65
#define STATE_MOVE_C 0x66

static unsigned int decodeA5(const unsigned char *field)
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
        buf[i] = g_obfStoreA[((row + step) & 7) * 255 + marker + 1];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    return *(unsigned int *)&buf[4] ^ key;
}

/* playerSoundQueuePattern  135 instructions
 * contract : (const unsigned char *pattern, const unsigned char *owner) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Copies a pattern of up to eight 16-byte entries into an owner's sound block, and
 * returns how many slots were used.
 *
 * ## Three counting passes before a single byte is copied
 *
 * The source length is counted by scanning for a 0xFF at `+0x00` of each 16-byte
 * entry; the destination's **free** count is accumulated with a `movz` on each
 * slot's `+0x00`; and the two are compared for equality. Only an exact match
 * proceeds -- fewer free slots than needed **and more** both return -1.
 *
 * That "more" case is the surprise: a pattern of three entries will not go into a
 * block with four free slots. The comparison is `bne`, not `slt`.
 *
 * ## The destination search restarts for every source entry
 *
 * The inner walk looks for a slot whose `+0x00` is zero, starting from the block base
 * each time. Since entries are written in order and a written slot is non-zero, the
 * search cost grows quadratically -- eight entries costs 36 probes. With eight slots
 * that is cheap enough that nobody noticed.
 *
 * ## Six fields are copied verbatim and one is computed
 *
 * Four bytes, five halfwords, then `+0x0e` gets `src[14] - src[15]` rather than
 * `src[14]`, and `+0x0f` gets `src[15]` unchanged. So one field arrives as a
 * difference -- a start offset relative to a length, most likely -- and copying it
 * straight would leave every queued pattern late by its own duration.
 *
 * ## A zero total at +0x0a plus +0x0c bumps +0x0a
 *
 * After the copy, `dst[0x0a] + dst[0x0c]` is tested and, if zero, `dst[0x0a]` is
 * incremented to 1. So a pattern with no timing at all is given one tick, which is
 * what stops it occupying a slot forever.
 *
 * ## The owner's group byte gates everything
 *
 * `owner->+0x557` of 0xFF returns 0 immediately -- the same sentinel
 * `playerSoundSilencePatternGroup` bails on, and the value `playerConstruct` seeds.
 */
int playerSoundQueuePattern_Metropolis(const unsigned char *pattern,
                                       const unsigned char *owner)
{
    unsigned char *block;
    int group;
    int srcCount;
    int freeCount;
    int i;
    int j;

    if (owner == 0) {
        return 0;
    }
    if (owner[0x557] == 0xFF) {
        return 0;
    }
    block = g_playerSoundBlocks
            + ((owner[0x54C] * 4 + owner[0x557]) << 7);

    srcCount = 0;
    for (i = 0; i < SOUND_SLOTS; i++) {
        if (pattern[i * SOUND_SLOT_BYTES] == 0xFF) {
            break;
        }
        srcCount++;
    }
    if (srcCount <= 0) {
        return -1;
    }

    freeCount = 0;
    for (i = 0; i < SOUND_SLOTS && freeCount < srcCount; i++) {
        if (block[i * SOUND_SLOT_BYTES] == 0) {
            freeCount++;
        }
    }
    if (freeCount != srcCount) {
        return -1;
    }

    j = 0;
    for (i = 0; i < srcCount; i++) {
        const unsigned char *src = pattern + i * SOUND_SLOT_BYTES;
        unsigned char *dst;

        if (block[0] == 0) {
            j = 0;
        } else {
            for (j = 1; j < SOUND_SLOTS; j++) {
                if (block[j * SOUND_SLOT_BYTES] == 0) {
                    break;
                }
            }
            if (j >= SOUND_SLOTS) {
                break;
            }
        }
        dst = block + j * SOUND_SLOT_BYTES;

        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        *(unsigned short *)(dst + 0x04) = *(const unsigned short *)(src + 0x04);
        *(unsigned short *)(dst + 0x06) = *(const unsigned short *)(src + 0x06);
        *(unsigned short *)(dst + 0x08) = *(const unsigned short *)(src + 0x08);
        *(unsigned short *)(dst + 0x0A) = *(const unsigned short *)(src + 0x0A);
        *(unsigned short *)(dst + 0x0C) = *(const unsigned short *)(src + 0x0C);
        dst[0x0E] = (unsigned char)(src[14] - src[15]);
        dst[0x0F] = src[15];

        if (*(short *)(dst + 0x0C) + *(short *)(dst + 0x0A) == 0) {
            *(unsigned short *)(dst + 0x0A) += 1;
        }
    }
    return j;
}

/* playerBeginMoveToPositionSequence  130 instructions
 * contract : (unsigned char *p, const float *target, int argB, int argA,
 *             float speed) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Starts a scripted move to a position, but only from one of three states -- and the
 * three checks are three full obfuscated decodes of the same field.
 *
 * ## Three decodes, three constants, one field
 *
 * `+0x19e4` against 0x64, then 0x65, then 0x66. Each is forty instructions of
 * gather; the compiler shared nothing. Two of the three *return* on a match, and only
 * the third proceeds -- so the logic is "state 0x66 only", written as two negative
 * tests and one positive.
 *
 * That inversion is worth stating: a reader who assumes the first match wins would
 * conclude 0x64 starts the sequence, when 0x64 is precisely the case that aborts.
 *
 * ## The target is stored before any of the gates
 *
 * The quadword at `+0x13c0`, the speed at `+0x13cc` and two zeroed words are written
 * first, so an aborted call still overwrites the previous target. The two argument
 * words at `+0x13d8`/`+0x13dc` and the active flag at `+0x13d4` are the only fields
 * the gates protect.
 *
 * ## The state change goes through the vtable, with state 102
 *
 * `p->+0x14`'s `+0x34` slot called as `(p, 102, 2, 0, 1)`. 102 is 0x66 -- the same
 * value the third decode tested for. So the function asserts the state it just
 * verified, which reads as redundant and is how the sequence re-enters itself on
 * later calls.
 */
void playerBeginMoveToPositionSequence_Metropolis(unsigned char *p,
                                                  const float *target, int argB,
                                                  int argA, float speed)
{
    int (*transition)(unsigned char *, int, int, int, int);

    *(long long *)(p + P_MOVE_TARGET) = *(const long long *)&target[0];
    *(long long *)(p + P_MOVE_TARGET + 8) = *(const long long *)&target[2];
    *(float *)(p + P_MOVE_SPEED) = speed;
    *(int *)(p + P_MOVE_SPEED + 4) = 0;
    *(int *)(p + P_MOVE_STATE) = 0;

    if (decodeA5(p + P_MARKER_A) == STATE_MOVE_A) {
        return;
    }
    if (decodeA5(p + P_MARKER_A) == STATE_MOVE_B) {
        return;
    }
    if (decodeA5(p + P_MARKER_A) != STATE_MOVE_C) {
        return;
    }

    transition = *(int (**)(unsigned char *, int, int, int, int))(
        *(unsigned char **)(p + 0x14) + 0x34);
    transition(p, 102, 2, 0, 1);

    *(int *)(p + P_MOVE_ARG_A) = argA;
    *(int *)(p + P_MOVE_STATE) = 1;
    *(int *)(p + P_MOVE_ARG_B) = argB;
}

/* playerEmitMovementImpactParticleBurst  134 instructions
 * contract : (unsigned char *p, int fadeCount, int probeCount, int spawnEffect)
 *            -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Three independent emitters in one function, each gated by its own argument.
 *
 * ## The effect anchor uses the ground Z, not the player's
 *
 * `effectOClass0307CreateAtDefaultAnchor` receives the player position quadword with
 * its Z **replaced** by `+0x2c0`. So the effect sits on the ground under the player
 * rather than at the player. Two constants, 2.25 and 1.025, and kind 3.
 *
 * ## The two loops draw from different distributions and neither is a burst of one
 *
 * The first spawns `fadeCount` move-fade particles: position jittered
 * +/-0.3 in X and Y, Z taken from the ground, and an alpha argument drawn between
 * 0.3 and 0.6 then paired with the constant 5250.0. The second spawns `probeCount`
 * ground-probe particles with a **random angle**, a radius up to 0.05, and X/Y offset
 * by that radius times 8.0 while the *direction* also carries it -- so the offset and
 * the velocity share one draw.
 *
 * ## The second loop's Z is subtracted, not added
 *
 * `groundZ - randomFloatRange(0, 0.2)` -- particles start *below* the ground plane
 * and rise. The first loop takes the ground Z unmodified. Two loops, two conventions,
 * fourteen instructions apart.
 *
 * ## Two independent random draws feed one spawn
 *
 * `randomIntMod(2)` and `randomIntRangeInclusive(90, 120)` become the last two
 * arguments. The first is a two-valued variant selector and the second a lifetime,
 * matching `playerEmitWalkGroundProbeParticle`'s 90..120 exactly -- so the two
 * emitters share a lifetime distribution.
 */
void playerEmitMovementImpactParticleBurst_Metropolis(unsigned char *p,
                                                      int fadeCount, int probeCount,
                                                      int spawnEffect)
{
    float pos[4];
    float spawn[4];
    int i;

    if (spawnEffect != 0) {
        pos[0] = *(float *)(p + P_POSITION);
        pos[1] = *(float *)(p + P_POSITION + 4);
        pos[2] = *(float *)(p + P_GROUND_Z);
        pos[3] = *(float *)(p + P_POSITION + 12);
        effectOClass0307CreateAtDefaultAnchor_Metropolis(pos, 3, 2.25f, 1.025f);
    }

    for (i = 0; i < fadeCount; i++) {
        float alpha;

        pos[0] = *(float *)(p + P_POSITION)
                 + randomFloatRange_Metropolis(-0.3f, 0.3f);
        pos[1] = *(float *)(p + P_POSITION + 4)
                 + randomFloatRange_Metropolis(-0.3f, 0.3f);
        pos[2] = *(float *)(p + P_GROUND_Z);

        alpha = randomFloatRange_Metropolis(0.3f, 0.6f);
        vaPartType2dSpawnMoveFadeAlpha_Metropolis(
            pos, (const float *)(p + P_GROUND_Z), -1, alpha, 5250.0f);
    }

    for (i = 0; i < probeCount; i++) {
        float angle = randomAngleRadians_Metropolis();
        float radius = randomFloatRange_Metropolis(0.0f, 0.05f);
        int variant;
        int lifetime;

        pos[0] = vaFastCosf_Metropolis(angle) * radius;
        pos[1] = vaFastSinf_Metropolis(angle) * radius;
        pos[2] = randomFloatRange_Metropolis(0.05f, 0.1333f);

        spawn[0] = *(float *)(p + P_POSITION) + pos[0] * 8.0f;
        spawn[1] = *(float *)(p + P_POSITION + 4) + pos[0] * 8.0f;
        spawn[2] = *(float *)(p + P_GROUND_Z)
                   - randomFloatRange_Metropolis(0.0f, 0.2f);

        variant = randomIntMod_Metropolis(2);
        lifetime = randomIntRangeInclusive_Metropolis(90, 120);
        vaPartType23SpawnGroundProbeFade_Metropolis(spawn, pos, variant, lifetime);
    }
}
