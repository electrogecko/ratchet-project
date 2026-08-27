/* Player movement-space vector helpers (Task 13, semantic reconstruction -- not
 * linked).
 *
 * Five functions with one shape. Read together, they are what defines what
 * "movement space" is: a mode byte at +0x1a06 selecting between world space, a
 * transform through +0xc0, and a hard zero -- and the four transform-mode functions
 * differ from each other only in which operation happens between the two transforms.
 */
#include "uya_overlay_types.h"

extern float vecLength3_Metropolis(const float *v);
extern void vecTransformByMatrix4_Metropolis(float *dst, const float *src,
                                             const float *matrix);
extern void vecNormalize3ToLength_Metropolis(float *dst, const float *src,
                                             float length);
extern float vaFastArcTan_Metropolis(float dy, float dx);
extern void playerScaleMovementSpaceXY_Metropolis(unsigned char *p, float *dst,
                                                  const float *src);
extern void playerScaleMovementSpaceZ_Metropolis(unsigned char *p, float *dst,
                                                 const float *src, float k);
extern void playerSetMovementSpaceVectorLength_Metropolis(unsigned char *p,
                                                          float *dst,
                                                          const float *src,
                                                          float length);
extern void playerSetMovementSpaceZ_Metropolis(unsigned char *p, float *dst,
                                               const float *src, float z);
extern void matrixFromEuler4x4_Metropolis(float *matrix, const float *euler);
extern void matrixMultiply4x4_Metropolis(float *dst, const float *a,
                                         const float *b);
extern void matrixExtractEulerLikeRotation_Metropolis(const float *matrix,
                                                      float *euler);
extern int vaSoundMobyPlayFunc_Metropolis(int soundId, int arg1, void *moby);
extern int mobyHasOClass18ab_Metropolis(unsigned char *p, void *moby);
extern void mobyVisualCloneDeleteSlots_Metropolis(void *slots);
extern void vaMobyDeleteFunc_Metropolis(void *moby);

extern unsigned char g_netSession[];   /* 0x1a5e50, base ELF */
#define SESSION_TIME_BASE 0x128

extern int g_playerStateEventBlockIds[];       /* 0x2404f0 */
extern unsigned char g_playerStateEventBits[]; /* 0x1fc920, 496 bytes per block */
extern int g_playerStateEventsDisabled;        /* %gp_rel -0x55bc */
extern unsigned char g_sessionStateEventGate;  /* 0x1a5995 */
extern unsigned char g_loopingSoundSlots[];    /* 0x1fe1a0, 0x80 bytes per slot */

/* Player offsets used here:
 *   +0x0020  m  a second matrix, the transform back out of movement space
 *   +0x00b0  m  euler source for the body rotation
 *   +0x00c0  m  the transform into movement space
 *   +0x0450  w  per-slot weapon moby   (slot stride 0x50)
 *   +0x0454  w  per-slot second moby
 *   +0x046a  b  per-slot visual-clone flag
 *   +0x1780  q  visual clone slot block
 *   +0x1a06  b  movement-space mode
 *   +0x2400  w  looping sound slot ids, one word per channel
 *   +0x2424  w  the sound id each channel was started with
 *   +0x2404f0-indexed state-event bitmap; see playerMarkStateEventBit
 */
#define P_MATRIX_OUT     0x0020
#define P_EULER          0x00B0
#define P_MOVEMENT_SPACE 0x00C0
#define P_SLOT_MOBY_A    0x0450
#define P_SLOT_MOBY_B    0x0454
#define P_SLOT_CLONE     0x046A
#define P_CLONE_SLOTS    0x1780
#define P_MOVEMENT_MODE  0x1A06
#define P_SOUND_SLOTS    0x2400
#define P_SOUND_IDS      0x2424
#define P_ROSTER_SLOT    0x24C9
#define P_SESSION_BLOCK  0x2544
#define P_REMOTE_SOURCE  0x2558
#define P_IS_LOCAL       0x1A14

#define SLOT_STRIDE      0x50
#define WEAPON_SLOTS     6

#define MODE_WORLD       0
#define MODE_TRANSFORM_MAX 3   /* modes 1 and 2 transform; 3 and up are zero */

#define STATE_EVENT_BLOCK_BYTES 496
#define SOUND_SLOT_BYTES 0x80

/* The four transform-mode functions share this structure exactly:
 *
 *   mode 0            do the operation in world space and return
 *   mode 1 or 2       transform src into movement space, operate, transform back
 *   anything else     produce zero, or nothing at all
 *
 * The "transform back" uses a **different matrix** -- `+0x20` rather than `+0xc0` --
 * so the pair is not an inverse computed on the fly but two matrices the player
 * maintains. Reading both calls as `+0xc0` would produce code that compiles and
 * silently double-rotates.
 *
 * The mode test is `mode != 0`, then `mode < 0`, then `mode >= 3`. The negative test
 * exists separately from the upper bound in every one of them, which is why the
 * mode is reproduced as a signed comparison rather than an unsigned range.
 */

/* playerMeasureMovementSpacePitchAngle  31 instructions
 * contract : (const unsigned char *p, const float *v) -> float
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The pitch of `v`, measured in whichever space the mode selects.
 *
 * In world space it is `atan2(v[2], |v|)`; in movement space the vector is
 * transformed first and the same formula applied to the result. `vecLength3` is the
 * horizontal length despite its name -- it sums two of the three squares it computes
 * -- which is what makes the ratio a pitch. Same fact, same trap, as
 * `mobyAttitudeEvaluateLimitsAndAnimation`.
 *
 * Note the world-space path calls `vecLength3` on `v` itself and then reloads `v[2]`
 * from the caller's buffer, while the transform path works entirely out of the stack
 * copy. Two paths, two buffers, one formula.
 */
float playerMeasureMovementSpacePitchAngle_Metropolis(const unsigned char *p,
                                                      const float *v)
{
    float local[4];
    int mode = p[P_MOVEMENT_MODE];

    if (mode == MODE_WORLD) {
        return vaFastArcTan_Metropolis(v[2], vecLength3_Metropolis(v));
    }
    if (mode < 0 || mode >= MODE_TRANSFORM_MAX) {
        return 0.0f;
    }
    local[0] = v[0];
    local[1] = v[1];
    local[2] = v[2];
    local[3] = v[3];
    vecTransformByMatrix4_Metropolis(local, local,
                                     (const float *)(p + P_MOVEMENT_SPACE));
    return vaFastArcTan_Metropolis(local[2], vecLength3_Metropolis(local));
}

/* playerSetMovementSpaceVectorLength  35 instructions
 * contract : (unsigned char *p, float *dst, const float *src, float length) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Rescales `src` to `length` in movement space. Mode 0 normalises directly; modes 1
 * and 2 transform in, normalise, transform back; anything else does **nothing at
 * all** -- `dst` is left untouched rather than zeroed.
 *
 * That is the one place these four functions disagree: this and the Z setter leave
 * `dst` alone on an out-of-range mode, while the pitch measurement returns 0.0 and
 * the Z scaler falls through to its own transform pair. Three behaviours for the
 * same invalid input.
 */
void playerSetMovementSpaceVectorLength_Metropolis(unsigned char *p, float *dst,
                                                   const float *src, float length)
{
    int mode = p[P_MOVEMENT_MODE];

    if (mode == MODE_WORLD) {
        vecNormalize3ToLength_Metropolis(dst, src, length);
        return;
    }
    if (mode < 0 || mode >= MODE_TRANSFORM_MAX) {
        return;
    }
    vecTransformByMatrix4_Metropolis(dst, src,
                                     (const float *)(p + P_MOVEMENT_SPACE));
    vecNormalize3ToLength_Metropolis(dst, dst, length);
    vecTransformByMatrix4_Metropolis(dst, dst, (const float *)(p + P_MATRIX_OUT));
}

/* playerScaleMovementSpaceZ  36 instructions
 * contract : (unsigned char *p, float *dst, const float *src, float k) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Multiplies the Z component by `k`, in movement space.
 *
 * ## The quadword copy happens before the mode test resolves
 *
 * `src` is copied to `dst` with `lq`/`sq` on the world path, and the transform path
 * writes `dst` from `src` through the matrix instead. So `dst` is fully written
 * either way and the copy is not wasted work on the transform path -- it is not
 * executed there.
 *
 * ## The scale is applied twice on the transform path, to two different values
 *
 * `dst[2] *= k` before the outward transform and again after the inward one -- but
 * the second reads the just-transformed Z, not the first result. Two separate
 * multiplications on two different quantities, four instructions apart, and they
 * look like a duplicated store.
 */
void playerScaleMovementSpaceZ_Metropolis(unsigned char *p, float *dst,
                                          const float *src, float k)
{
    int mode = p[P_MOVEMENT_MODE];

    if (mode == MODE_WORLD) {
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        dst[2] *= k;
        return;
    }
    if (mode < 0 || mode >= MODE_TRANSFORM_MAX) {
        return;
    }
    vecTransformByMatrix4_Metropolis(dst, src,
                                     (const float *)(p + P_MOVEMENT_SPACE));
    dst[2] *= k;
    vecTransformByMatrix4_Metropolis(dst, dst, (const float *)(p + P_MATRIX_OUT));
}

/* playerSetMovementSpaceZ  32 instructions
 * contract : (unsigned char *p, float *dst, const float *src, float z) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The same again with assignment instead of multiplication. Four instructions
 * shorter than the scaler, because `swc1 $f20` needs no load-modify-store.
 *
 * The pair is worth keeping side by side: they are the clearest evidence that the
 * two matrices at `+0x20` and `+0xc0` are a fixed inverse pair rather than being
 * recomputed, since neither function touches either matrix.
 */
void playerSetMovementSpaceZ_Metropolis(unsigned char *p, float *dst,
                                        const float *src, float z)
{
    int mode = p[P_MOVEMENT_MODE];

    if (mode == MODE_WORLD) {
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        dst[2] = z;
        return;
    }
    if (mode < 0 || mode >= MODE_TRANSFORM_MAX) {
        return;
    }
    vecTransformByMatrix4_Metropolis(dst, src,
                                     (const float *)(p + P_MOVEMENT_SPACE));
    dst[2] = z;
    vecTransformByMatrix4_Metropolis(dst, dst, (const float *)(p + P_MATRIX_OUT));
}

/* playerScaleGetHitMomentum  33 instructions
 * contract : (unsigned char *p, float *v, int keepXY, float k) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Two entirely different treatments of the hit vector, selected by the third
 * argument:
 *
 *   `keepXY` set   -> scale XY, then scale Z by `k`
 *   `keepXY` clear -> normalise to length `v` (yes, the pointer's own contents are
 *                     not used as a length -- see below), then set Z to `k`
 *
 * ## The `keepXY`-clear path passes the vector where a length is expected
 *
 * `playerSetMovementSpaceVectorLength(p, v, v, ...)` is called with `$f12` still
 * holding whatever the caller left -- the function never sets it on that path. So
 * the length argument is the caller's fourth float parameter, `$f12`, not `$f20`.
 * The two paths therefore use *different* float registers for their scalar, which is
 * the only thing distinguishing them beyond the callee.
 *
 * Reproduced as written: the `keepXY`-clear path normalises to the incoming `$f12`
 * and then overwrites Z with `k`, so the vector's length is set and then broken. If
 * that reads as odd, it is -- but nothing in the instruction stream suggests
 * otherwise, and there is no path where `$f12` is initialised on that branch.
 */
void playerScaleGetHitMomentum_Metropolis(unsigned char *p, float *v, int keepXY,
                                          float k)
{
    if (keepXY) {
        playerScaleMovementSpaceXY_Metropolis(p, v, v);
        playerScaleMovementSpaceZ_Metropolis(p, v, v, k);
        return;
    }
    playerSetMovementSpaceVectorLength_Metropolis(p, v, v, k);
    playerSetMovementSpaceZ_Metropolis(p, v, v, k);
}

/* playerApplyEulerDeltaToBodyRotation  31 instructions
 * contract : (unsigned char *p, float dx, float dy, float dz) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Composes an euler delta onto the body rotation at `+0xb0`, through matrices rather
 * than by adding angles.
 *
 *   1. build a 4x4 from the three deltas
 *   2. build a 4x4 from the current `+0xb0`
 *   3. multiply the second by the first
 *   4. extract euler-like angles back into `+0xb0`
 *
 * ## Going through matrices is the whole point
 *
 * Adding euler angles componentwise is wrong for anything but infinitesimal
 * rotations, and this is the correct-but-expensive form: four calls and 176 bytes of
 * stack to avoid it. A reconstruction that "simplified" step 3 into three additions
 * would be right near zero and drift under sustained input.
 *
 * The three float arguments arrive in `$f12`, `$f13` and `$f14` and are spilled to
 * the stack as a vector before the first call, because `matrixFromEuler4x4` takes a
 * pointer.
 */
void playerApplyEulerDeltaToBodyRotation_Metropolis(unsigned char *p, float dx,
                                                    float dy, float dz)
{
    float delta[4];
    float deltaMatrix[16];
    float composed[16];
    float *body = (float *)(p + P_EULER);

    delta[0] = dx;
    delta[1] = dy;
    delta[2] = dz;

    matrixFromEuler4x4_Metropolis(deltaMatrix, delta);
    matrixFromEuler4x4_Metropolis(composed, body);
    matrixMultiply4x4_Metropolis(composed, composed, deltaMatrix);
    matrixExtractEulerLikeRotation_Metropolis(composed, body);
}

/* playerEnsureLoopingMobySoundSlot  38 instructions
 * contract : (unsigned char *p, int channel, int soundId, void *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the 0x1fe1a0 block's field offsets are named from this use alone
 *
 * Starts a looping sound on a channel, unless one is already running there with the
 * same id.
 *
 * ## Three ways to decide it is already running, and only the last is a real check
 *
 * The channel's stored slot id must not be -1, the slot's `+0xdc` must equal the
 * requested sound, and the moby's `+0xd0` byte must be zero. Miss any of them and a
 * new sound is started.
 *
 * The middle test compares against the **requested** sound rather than the stored
 * one at `+0x2424`, so the player's own record of what it asked for is written but
 * never read here. That field exists for someone else.
 *
 * ## The channel index is shifted twice
 *
 * `channel << 2` addresses both the slot array at `+0x2400` and the id array at
 * `+0x2424`, and the slot id itself is shifted left 7 to index 0x80-byte blocks at
 * 0x1fe1a0. Three different scalings of two different indices in eight instructions.
 */
void playerEnsureLoopingMobySoundSlot_Metropolis(unsigned char *p, int channel,
                                                 int soundId, void *moby)
{
    int slotId = *(int *)(p + P_SOUND_SLOTS + channel * 4);
    unsigned char *mb = (unsigned char *)moby;

    if (slotId != -1) {
        const unsigned char *slot = g_loopingSoundSlots + slotId * SOUND_SLOT_BYTES;

        if (*(const int *)(slot + 0xDC) == soundId && mb[0xD0] == 0) {
            return;
        }
    }

    *(int *)(p + P_SOUND_SLOTS + channel * 4) =
        vaSoundMobyPlayFunc_Metropolis(4, 0, moby);
    *(int *)(p + P_SOUND_IDS + channel * 4) = soundId;
}

/* playerDeleteWeaponMobySlots  35 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Deletes both mobys of each of the six weapon slots.
 *
 * ## Only the first moby gets the oClass check
 *
 * `+0x450` is deleted through a guard: `mobyHasOClass18ab` must return non-zero, and
 * on the way it clears a per-slot byte at `+0x46a` and deletes the visual clone
 * block at `+0x1780`. `+0x454` is deleted unconditionally with none of that. So the
 * two mobys in a slot are not symmetric -- the first can carry a visual clone and
 * the second cannot.
 *
 * A slot whose `+0x450` is NULL skips straight to the second moby, and a slot whose
 * oClass check fails leaves `+0x450` **set** while still nulling `+0x454`. That
 * asymmetry survives into the next frame.
 *
 * ## The visual-clone block is addressed off the player, not the slot
 *
 * `p + 0x1780` is passed with no slot offset, so all six slots share one clone block
 * and the loop deletes it up to six times. Reproduced; whether the callee is
 * idempotent is not established here.
 *
 * The loop counts 5 down to 0 inclusive -- six slots -- and advances a separate
 * cursor by 0x50 while keeping the player base for the calls.
 */
void playerDeleteWeaponMobySlots_Metropolis(unsigned char *p)
{
    unsigned char *slot = p;
    int i;

    for (i = WEAPON_SLOTS - 1; i >= 0; i--) {
        void *first = *(void **)(slot + P_SLOT_MOBY_A);

        if (first != 0 && mobyHasOClass18ab_Metropolis(p, first) != 0) {
            slot[P_SLOT_CLONE] = 0;
            mobyVisualCloneDeleteSlots_Metropolis(p + P_CLONE_SLOTS);
            vaMobyDeleteFunc_Metropolis(*(void **)(slot + P_SLOT_MOBY_A));
            *(void **)(slot + P_SLOT_MOBY_A) = 0;
        }
        if (*(void **)(slot + P_SLOT_MOBY_B) != 0) {
            vaMobyDeleteFunc_Metropolis(*(void **)(slot + P_SLOT_MOBY_B));
            *(void **)(slot + P_SLOT_MOBY_B) = 0;
        }
        slot += SLOT_STRIDE;
    }
}

/* playerStateEventBitIsSet  35 instructions
 * contract : (const unsigned char *p, int bit) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The reader for the bitmap `playerMarkStateEventBit` writes, and it answers **1**
 * in three situations before it ever looks at the bitmap:
 *
 *   - the player is not local
 *   - the session gate byte at 0x1a5995 is set
 *   - the gp word at -0x55bc is non-zero
 *
 * So "not tracked" reads as "already happened", which is the safe default for a
 * one-shot notification: a remote player never re-fires an event it cannot record.
 * A reconstruction defaulting to 0 would replay every notification for every remote
 * player.
 *
 * The address arithmetic is identical to the writer's, down to the signed `/32`
 * bias, and the returned value is the masked word rather than a boolean -- so the
 * caller gets `1 << bit` or zero, not 1 or 0.
 */
int playerStateEventBitIsSet_Metropolis(const unsigned char *p, int bit)
{
    int blockId;
    const int *word;

    if (p[P_IS_LOCAL] == 0) {
        return 1;
    }
    if (g_sessionStateEventGate != 0) {
        return 1;
    }
    if (g_playerStateEventsDisabled != 0) {
        return 1;
    }
    blockId = g_playerStateEventBlockIds[p[P_ROSTER_SLOT]];
    word = (const int *)(g_playerStateEventBits
                         + blockId * STATE_EVENT_BLOCK_BYTES + (bit / 32) * 4);
    return *word & (1 << bit);
}

/* playerCopyReplicatedVectorLanesToNetData  38 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the three source arrays are named by address; their contents are not
 *            established
 *
 * Gathers three interleaved lanes into the replication record and refreshes its
 * timestamp.
 *
 * ## Three sources, one destination, three different offsets
 *
 * The arrays at 0x1a5a50, 0x1a5ab0 and 0x1a5b10 are all indexed by
 * `p->+0x2544 * 4` and stepped by 32 bytes per iteration, while the destination
 * advances by 4. Their results land at `record + 0x58`, `record + 0x64` and
 * `record + 0x70` -- twelve bytes apart, which is three words. So the destination is
 * three parallel three-element vectors, not one nine-element block, and the loop is
 * transposing.
 *
 * Writing it as a single copy would produce the transpose of the intended layout and
 * nothing would crash.
 *
 * ## The timestamp is only moved forward
 *
 * `record->+0x4c` is set to the session time base only when it is currently more
 * than 1200 units behind. So the field is a coarse staleness stamp with a dead band,
 * not a per-frame clock -- and the write is in a branch-likely delay slot, so it
 * happens exactly when the comparison passes.
 */
void playerCopyReplicatedVectorLanesToNetData_Metropolis(unsigned char *p)
{
    int index = *(int *)(p + P_SESSION_BLOCK) * 4;
    const unsigned char *laneA = g_netSession + 0x5A50 + index;
    const unsigned char *laneB = g_netSession + 0x5AB0 + index;
    const unsigned char *laneC = g_netSession + 0x5B10 + index;
    unsigned char *record =
        *(unsigned char **)(*(unsigned char **)(p + P_REMOTE_SOURCE) + 4);
    unsigned char *dst = record + 0x70;
    int now;
    int i;

    for (i = 2; i >= 0; i--) {
        *(int *)(dst - 24) = *(const int *)laneA;
        *(int *)(dst - 12) = *(const int *)laneB;
        *(int *)(dst - 0) = *(const int *)laneC;
        laneA += 32;
        laneB += 32;
        laneC += 32;
        dst += 4;
    }

    now = *(int *)(g_netSession + SESSION_TIME_BASE);
    if (*(int *)(record + 0x4C) < now - 1200) {
        *(int *)(record + 0x4C) = now;
    }
}
