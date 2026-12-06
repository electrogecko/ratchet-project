/* Player death request (with score packet) and assist-target scoring
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void *vaGuberGetObjectByUID_Metropolis(int uid);
extern int matchHudMapActorOClassToPseudoPlayerId_Metropolis(int oClass);
extern int randomIntMod_Metropolis(int modulus);
extern void matchStateApplyForwardedScoreEvent_Metropolis(const void *packet);
extern int playerResolveLinked0cbeControlUiOffset_Metropolis(unsigned char *p);
extern float vecDistance_Metropolis(const float *a, const float *b);
extern float vecDistance3_Metropolis(const float *a, const float *b);
extern float vaFastArcTan_Metropolis(float y, float x);
extern float angleAbsDelta_Metropolis(float a, float b);
extern int mobyIsDynamicClassTag9_Metropolis(const void *moby);
extern int netBroadcastPlayerEvent_base(unsigned int flags, void *conn, int dest,
                                        void *ctx, int bytes, const void *payload);

extern unsigned char g_obfStoreA[];   /* 0x3b6fe0 */
extern unsigned int g_obfSalt;        /* 0x248048 */
extern unsigned char g_netSession[];  /* 0x1a5e50 */
extern void *g_deathEventContext;     /* 0x240738 */

#define P_POSITION      0x00A0
#define P_GROUND_TARGET 0x02A8
#define P_DEATH_MARKER  0x031C   /* obfuscated: store A, stride 255, step 3, divide */
#define P_RESPAWN_TIMER 0x0610
#define P_MARKER_A      0x19E4
#define P_MARKER_D      0x1A08
#define P_IS_LOCAL      0x1A14
#define P_DEATH_LATCH   0x1A13
#define P_TARGET_ENABLE 0x24FE
#define P_HIT_ID        0x24CC
#define P_HIT_CAUSE     0x24D0
#define P_DEATH_FLAG    0x2501
#define P_HIT_FILTER    0x2548
#define P_PLAYER_INDEX  0x2544
#define P_AIM_ORIGIN    0x23A0
#define P_AIM_PITCH     0x23B4
#define P_AIM_ROLL      0x23B8

#define SESSION_CLOCK    296
#define SESSION_SUPPRESS 368
#define SESSION_FLAGS    2004

#define STATE_DEAD_90 0x90
#define STATE_MARK_14 0x14
#define STATE_AIM_1   0x01
#define STATE_AIM_1D  0x1D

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

/* The step-3 writer. The halfword duplication is the whole point -- see the notes. */
static void encodeA3Div(unsigned char *field, unsigned short value)
{
    unsigned char buf[8];
    unsigned int address = (unsigned int)(field - (unsigned char *)0);
    unsigned int raw;
    unsigned int marker;
    unsigned int key;
    unsigned int row;
    int i;
    int step;

    if (*field == 0) {
        *field = ++g_obfStoreA[0];
    } else {
        unsigned char old = *field;
        *field = g_obfStoreA[1];
        g_obfStoreA[1] = old;
    }

    raw = ((unsigned int)value << 16) | value;
    key = *(unsigned int *)&g_obfStoreA[((address * g_obfSalt) % 510) * 4];
    *(unsigned int *)&buf[0] = address ^ key;
    *(unsigned int *)&buf[4] = raw ^ key;

    marker = *field;
    row = (address - marker) & 7;
    for (i = 0, step = 0; step < 24; i++, step += 3) {
        g_obfStoreA[((row + step) & 7) * 255 + marker + 1] = buf[i];
    }
}

/* playerRequestDeath  251 instructions
 * contract : (unsigned char *p, int silent) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Builds the death/score packet, broadcasts it, applies it locally, and transitions to
 * state 144.
 *
 * ## THE DIVIDE LAYER IS AN IDENTITY, AND THIS FUNCTION PROVES IT
 *
 * The writer at `+0x2f4..+0x3a4` encodes `+0x31c` with the step-3 parameters, and the
 * value it stores is **the same halfword in both halves of a word**:
 *
 *     raw = (v << 16) | (v & 0xffff)     `sll`/`andi`/`or`
 *
 * Feed that through the reader every step-3 consumer uses:
 *
 *     hi        = raw >> 16              = v
 *     raw ^ hi  = ((v<<16)|v) ^ v        = v << 16
 *     ((v<<16) << 16) + 1                = 1        (32-bit truncation)
 *     hi / 1                             = v
 *
 * So `value = hi / (((value ^ hi) << 16) + 1)` returns exactly the halfword that was
 * written. The division is never a division -- it is a **tamper check**. Corrupt either
 * half independently and the denominator stops being 1, so a patched field decodes to
 * garbage instead of a plausible neighbouring value.
 *
 * That closes the last unexplained piece of the obfuscation scheme. The "divide layer"
 * is not an encoding at all, and every reconstruction that carried it as one was
 * modelling an integrity check as arithmetic.
 *
 * ## The packet is twelve bytes assembled out of order
 *
 * `buf[0]` a pseudo-player id, `buf[1]` the killer's decoded state, `buf[2]` this
 * player's index, `buf[3]` the attribution cause, `buf[4]` a `randomIntMod(16)` nonce,
 * `buf[8..11]` the attributed guber uid. Bytes 5..7 are never written. The nonce lands
 * in a delay slot after the uid store, so the two are interleaved.
 *
 * ## `buf[0]` has three different sources
 *
 * The attributed object resolves to a player -> its `+0x2544` index; to a type-2 object
 * with a moby -> `matchHudMapActorOClassToPseudoPlayerId(oClass)`; anything else -> -1.
 * Three producers for one byte, and the middle one runs an oClass through a mapping
 * table, so the byte is a *pseudo* player id, not an index.
 *
 * ## It is broadcast and then applied locally, unconditionally
 *
 * `session[368]` suppresses only the broadcast; `matchStateApplyForwardedScoreEvent` on
 * the same buffer runs either way. So a suppressed session still scores -- the flag
 * gates the wire, not the effect.
 *
 * ## The packet block runs only for local players not in state 0x14
 *
 * `+0x1a14` zero, or `+0x1a08` decoding to 0x14, skips all of it -- straight to the
 * marker write and the transition. So a remote death still writes `+0x31c` and still
 * transitions; it just does not score.
 *
 * ## `silent` is the only use of the second argument
 *
 * It selects 1 or 0 into `+0x2501` and nothing else. Two branches, two stores, one
 * byte.
 */
void playerRequestDeath_Metropolis(unsigned char *p, int silent)
{
    unsigned char packet[16];
    unsigned char *obj;
    int uiOffset;

    if (decodeA5(p + P_MARKER_A) == STATE_DEAD_90) {
        return;
    }

    p[P_DEATH_FLAG] = silent ? 1 : 0;

    if (p[P_IS_LOCAL] != 0 && decodeA5(p + P_MARKER_D) != STATE_MARK_14) {
        obj = (unsigned char *)vaGuberGetObjectByUID_Metropolis(
            *(int *)(p + P_HIT_ID));

        packet[0] = (unsigned char)-1;
        if (obj != 0) {
            if ((obj[3] & 0xF) == 0) {
                int (*reject)(void *, int) =
                    *(int (**)(void *, int))(*(unsigned char **)(obj + 0x14) + 0x1C);

                if (!reject(obj, *(int *)(p + P_HIT_FILTER))) {
                    packet[0] = obj[P_PLAYER_INDEX];
                    goto have_id;
                }
            }
            if ((obj[3] & 0xF) == 2 && *(void **)(obj + 28) != 0) {
                packet[0] = (unsigned char)
                    matchHudMapActorOClassToPseudoPlayerId_Metropolis(
                        *(short *)(*(unsigned char **)(obj + 28) + 170));
            }
        }
    have_id:
        packet[2] = p[P_PLAYER_INDEX];
        packet[1] = (unsigned char)decodeA5(p + P_MARKER_A);
        packet[3] = p[P_HIT_CAUSE];
        *(int *)&packet[8] = *(int *)(p + P_HIT_ID);
        packet[4] = (unsigned char)randomIntMod_Metropolis(16);

        if (*(int *)(g_netSession + SESSION_SUPPRESS) == 0) {
            netBroadcastPlayerEvent_base(
                g_netSession[SESSION_FLAGS] | 0x40,
                *(void **)(g_netSession + 4), -1, g_deathEventContext, 12, packet);
        }
        matchStateApplyForwardedScoreEvent_Metropolis(packet);
    }

    uiOffset = (short)playerResolveLinked0cbeControlUiOffset_Metropolis(p);
    encodeA3Div(p + P_DEATH_MARKER, (unsigned short)uiOffset);

    *(int *)(p + P_RESPAWN_TIMER) = 0;
    p[P_DEATH_LATCH] = 0;

    (*(int (**)(unsigned char *, int, int, int, int))(
        *(unsigned char **)(p + 0x14) + 52))(p, 144, 0, 1, 1);
}

/* playerScoreAssistTargetWorld  251 instructions
 * contract : (unsigned char *p, const float *target, int *outInRange,
 *             float refYaw, float distBonus, float yawLimit, float pitchLimit)
 *             -> float score
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Scores one candidate target for aim assist: distance, yaw error and pitch error,
 * combined, with an out-of-range flag written through a pointer.
 *
 * ## Seven arguments, four of them floats in `$f12`-`$f15`
 *
 * All four are saved into `$f20`, `$f24`, `$f25`, `$f26` before anything else -- and
 * `$f20` is later **overwritten** by the aim-relative yaw. So the first float argument
 * has a live range that ends halfway through the function, and its register is reused
 * for a different quantity with the same units.
 *
 * ## The Z used for distance depends on a state
 *
 * The scratch copy of `+0xa0` has its Z replaced by `+0x2a8` (the ground target) when
 * the primary marker decodes to 0x14. Every distance and pitch after that sees the
 * substituted value, so in that state the player is scored from ground level rather
 * than from its own height.
 *
 * ## Two independent angle pairs, and which one wins is decided by a comparison
 *
 * The first pair is measured from the player's position against `refYaw`. The second is
 * measured from `+0x23a0` (the aim origin) against `+0x23b8`/`-(+0x23b4)`. The second
 * runs only for states 1 and 0x1d or when `+0x24fe` is set, and it replaces the first
 * **only if its pitch error is smaller than its yaw error** -- a comparison between two
 * different axes of the same measurement, not between the two candidate pairs.
 *
 * That is the one place a reasonable reading goes wrong: the natural guess is "use the
 * aim-relative pair if it is tighter", and the code instead compares pitch against yaw
 * within the new pair.
 *
 * ## The out-of-range flag has three writers and no clearer
 *
 * Set when the distance exceeds `distBonus`, when `yawLimit` is positive and exceeded,
 * and when `pitchLimit` is positive and exceeded. It is zeroed once at entry and never
 * again, so the three conditions are an OR accumulated across the function.
 *
 * Both limit tests are guarded by `limit > 0` first -- a zero or negative limit disables
 * that axis entirely rather than rejecting everything.
 *
 * ## The score is distance scaled by its own angle error
 *
 * `score = dist + (yawErr + pitchErr) * dist`. The angle sum multiplies the distance
 * rather than being added to it, so angular error costs proportionally more the further
 * away the target is.
 *
 * ## The penalty is an OR of a class test and a byte compare
 *
 * `mobyIsDynamicClassTag9(target)` **or** `target->+0x24->+0x46 == 22` adds
 * `distBonus * 0.8`. Two unrelated ways of recognising the same category, and the
 * second dereferences a pointer the first does not touch.
 */
float playerScoreAssistTargetWorld_Metropolis(unsigned char *p, const float *target,
                                              int *outInRange, float refYaw,
                                              float distBonus, float yawLimit,
                                              float pitchLimit)
{
    float origin[4];
    float dist;
    float horiz;
    float yawErr;
    float pitchErr;
    float angleSum;
    float score;

    *outInRange = 0;

    origin[0] = *(const float *)(p + P_POSITION);
    origin[1] = *(const float *)(p + P_POSITION + 4);
    origin[2] = *(const float *)(p + P_POSITION + 8);
    origin[3] = *(const float *)(p + P_POSITION + 12);

    if (decodeA5(p + P_MARKER_A) == STATE_MARK_14) {
        origin[2] = *(const float *)(p + P_GROUND_TARGET);
    }

    dist = vecDistance_Metropolis(origin, target + 4);
    if (dist > distBonus) {
        *outInRange = 1;
    }

    yawErr = angleAbsDelta_Metropolis(
        vaFastArcTan_Metropolis(target[4] - origin[0], target[5] - origin[1]),
        refYaw);
    angleSum = yawErr;

    horiz = vecDistance3_Metropolis(origin, target + 4);
    pitchErr = angleAbsDelta_Metropolis(
        vaFastArcTan_Metropolis(horiz, target[6] - origin[2]), 0.0f);

    if (decodeA5(p + P_MARKER_A) == STATE_AIM_1
        || decodeA5(p + P_MARKER_A) == STATE_AIM_1D
        || p[P_TARGET_ENABLE] != 0) {

        float aimYaw;
        float aimPitch;

        aimYaw = angleAbsDelta_Metropolis(
            vaFastArcTan_Metropolis(
                target[4] - *(const float *)(p + P_AIM_ORIGIN),
                target[5] - *(const float *)(p + P_AIM_ORIGIN + 4)),
            *(const float *)(p + P_AIM_ROLL));

        horiz = vecDistance3_Metropolis((const float *)(p + P_AIM_ORIGIN),
                                        target + 4);
        aimPitch = angleAbsDelta_Metropolis(
            vaFastArcTan_Metropolis(
                horiz, target[6] - *(const float *)(p + P_AIM_ORIGIN + 8)),
            -*(const float *)(p + P_AIM_PITCH));

        pitchErr = aimPitch;
        yawErr = aimPitch;
        if (aimPitch < aimYaw) {
            angleSum = aimYaw + aimPitch;
            yawErr = aimYaw;
        }
    }

    if (yawLimit > 0.0f && yawErr > yawLimit) {
        *outInRange = 1;
    }
    if (pitchLimit > 0.0f && pitchErr > pitchLimit) {
        *outInRange = 1;
    }

    score = dist + angleSum * dist;

    if (mobyIsDynamicClassTag9_Metropolis(target)
        || (target != 0 && *(void *const *)((const unsigned char *)target + 36) != 0
            && ((const unsigned char *)*(void *const *)(
                    (const unsigned char *)target + 36))[70] == 22)) {
        score += distBonus * 0.80000001f;
    }
    return score;
}
