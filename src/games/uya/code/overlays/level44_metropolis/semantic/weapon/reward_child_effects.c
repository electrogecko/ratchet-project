/* Weapon-reward child effect mobys 0x1b35 and 0x1b1e (Task 13, semantic reconstruction --
 * not linked). */
#include "uya_overlay_types.h"

extern void *vaMobyCreateFunc_Metropolis(int oClass, int pvarBytes);
extern void mobySpawnInitFromSource_Metropolis(void *moby, void *source);
extern void *mobyGetPVarStateObject_Metropolis(void *moby);
extern void vecNormalizeToLength_Metropolis(float length, float *dst, const float *src);
extern void vecCross_Metropolis(float *dst, const float *a, const float *b);

#define MOBY_BSPHERE     0x0000
#define MOBY_POSITION    0x0010
#define MOBY_STATE       0x0020
#define MOBY_UPDATE_DIST 0x0030
#define MOBY_DRAWN       0x0031
#define MOBY_DRAW_DIST   0x0032
#define MOBY_MODE_BITS   0x0034
#define MOBY_PVAR        0x0068
#define MOBY_RMTX        0x0070
#define MOBY_SCALE       0x00A0
#define MOBY_PCLASS      0x00B0
#define MOBY_PPARENT     0x00B8
#define CLASS_GSCALE     0x0020

#define STATE_OBJ_FLAGS  0x001E
#define STATE_OBJ_KIND   0x000B

/* ## ABI NOTE THAT APPLIES TO BOTH FUNCTIONS BELOW AND TO THEIR CALLERS
 *
 * Both take mixed integer and float arguments, and **only two floats got FP registers**.
 * `$f12` and `$f13` carry two of them; four more float values arrive in `$a3`, `$t0`, `$t1`
 * and `$t2` as raw 32-bit words. They are moved with `daddu` and stored with `sw` -- never
 * through `mtc1` or `cvt` -- and land in float-typed pvar fields.
 *
 * So a caller cannot be reconstructed by assuming every float argument is in an `$f`
 * register. Ghidra reports these as "Unknown calling convention" and names them
 * `in_a3_lo`, `in_t0_lo`, `in_t1_lo`, `in_t2_lo`; those are float parameters, not spare
 * integers.
 */

/* weaponRewardCreateChildEffect1b35  68 instructions
 * contract : (void *sourceMoby, const float *position, void *parent,
 *             float f0, float f1, float f2, float f3, float f4, float f5) -> void *
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the nine parameters are recovered from read-before-write analysis of the
 *            argument registers; their order in the source declaration is the ABI's, but
 *            which pvar field each one feeds is read off the stores
 *
 * Creates the 0x1b35 child effect with a 128-byte pvar block.
 *
 * ## THE MOBY'S POSITION IS SEEDED FROM THE SOURCE'S BOUNDING SPHERE
 *
 * `lq $3, 0($19)` / `sq $3, 16($7)` -- offset 0 of the source is its bounding sphere, offset
 * 16 of the new moby is its position. A four-float copy that reinterprets a sphere's centre
 * and radius as a position and its fourth component.
 *
 * ## 20 is stored into a float-typed field as an integer
 *
 * `sw $6, 36($2)` with `$6 = 20` puts the bit pattern `0x14` where the surrounding fields
 * hold floats. Read as a float that is 2.8e-44. So the field is an int in a run of floats,
 * and the decompiler's float rendering of it is a red herring.
 *
 * ## Two quads and eight words, with a `sq $0` clearing sixteen bytes mid-sequence
 *
 * `sq $0, 16($2)` zeroes pvar[16..31] between two stores that write pvar[0..15] and
 * pvar[32..]. The zeroing is not at the start, so it must not be hoisted.
 */
void *weaponRewardCreateChildEffect1b35_Metropolis(void *sourceMoby,
                                                   const float *position, void *parent,
                                                   float f0, float f1, float f2,
                                                   float f3, float f4, float f5)
{
    unsigned char *moby;
    unsigned char *pvar;

    moby = (unsigned char *)vaMobyCreateFunc_Metropolis(0x1B35, 0x80);
    if (moby == 0) {
        return moby;
    }

    moby[MOBY_UPDATE_DIST] = 0xFF;
    *(unsigned short *)(moby + MOBY_MODE_BITS) |= 0x41;
    *(short *)(moby + MOBY_DRAW_DIST) = 0xFF;
    moby[MOBY_DRAWN] = 1;
    *(void **)(moby + MOBY_PPARENT) = parent;
    moby[MOBY_STATE] = 0;

    pvar = *(unsigned char **)(moby + MOBY_PVAR);
    *(long long *)(moby + MOBY_POSITION) =
        *(long long *)((unsigned char *)sourceMoby + MOBY_BSPHERE);
    *(long long *)(moby + MOBY_POSITION + 8) =
        *(long long *)((unsigned char *)sourceMoby + MOBY_BSPHERE + 8);

    *(float *)(pvar + 64) = f2;    /* $t1 */
    *(float *)(pvar + 68) = f3;    /* $t2 */
    *(int *)(pvar + 36) = 20;
    *(float *)(pvar + 40) = 0.05f;
    *(float *)(pvar + 32) = f4;    /* $f12 */
    *(float *)(pvar + 60) = f1;    /* $t0 */

    *(long long *)(pvar + 16) = 0;
    *(long long *)(pvar + 24) = 0;
    *(long long *)(pvar + 0) = *(long long *)&position[0];
    *(long long *)(pvar + 8) = *(long long *)&position[2];

    *(float *)(pvar + 52) = f5;    /* $f13 */
    *(float *)(pvar + 56) = f0;    /* $a3 */
    *(int *)(pvar + 48) = 0;

    return moby;
}

/* weaponRewardCreateChildEffect1b1e  105 instructions
 * contract : (void *sourceMoby, const float *position, const float *velocity,
 *             float f0, float f1, void *stateSource, float f2,
 *             float f3, float f4, float f5) -> void *
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : same parameter-recovery caveat as above, and `$t1` is used as a *pointer*
 *            here (it is null-tested and passed to `mobyGetPVarStateObject`) while its
 *            neighbours in the same register class carry floats -- so this one's argument
 *            list genuinely mixes the two in the integer registers
 *
 * Creates the 0x1b1e child effect, oriented along its velocity.
 *
 * ## THE ROTATION MATRIX IS BUILT BY TWO CROSSES THAT READ EACH OTHER'S OUTPUT
 *
 *     rMtx[0] = normalize(velocity)
 *     cross(rMtx[4], rMtx[0], rMtx[8])     -- rMtx[8] is still uninitialised here
 *     cross(rMtx[8], rMtx[4], rMtx[0])
 *
 * The first cross reads `rMtx+8` before anything has written it, so the second row depends
 * on whatever `vaMobyCreateFunc` left in the block. The third row is then rebuilt from the
 * second, which makes the basis orthonormal again -- but the *sign* of the second row is
 * inherited from uninitialised memory.
 *
 * That is a real bug in the original and it must be reproduced. `weaponRewardBuildFacingVector`
 * in the same family does the same job correctly with an explicit reference axis.
 *
 * ## The state-object hookup writes a flag bit and then chooses between two pvar values
 *
 * If `$t1` is non-null the moby gains mode bit `0x100` unconditionally, and only then is the
 * state object fetched. A null state object leaves the pvar field untouched -- not zeroed --
 * so the flag can be set with no backing pointer.
 *
 * ## Scale is half the class scale
 *
 * `moby->scale = pClass->gScale * 0.5f`, applied last, after everything else including the
 * conditional block.
 */
void *weaponRewardCreateChildEffect1b1e_Metropolis(void *sourceMoby,
                                                   const float *position,
                                                   const float *velocity,
                                                   float f0, float f1, void *stateSource,
                                                   float f2, float f3, float f4, float f5)
{
    unsigned char *moby;
    unsigned char *pvar;
    unsigned char *stateObj;
    float dir[4];

    moby = (unsigned char *)vaMobyCreateFunc_Metropolis(0x1B1E, 0x80);
    if (moby == 0) {
        return moby;
    }

    pvar = *(unsigned char **)(moby + MOBY_PVAR);
    mobySpawnInitFromSource_Metropolis(moby, sourceMoby);

    *(long long *)(moby + MOBY_POSITION) = *(long long *)&position[0];
    *(long long *)(moby + MOBY_POSITION + 8) = *(long long *)&position[2];

    dir[0] = velocity[0];
    dir[1] = velocity[1];
    dir[2] = velocity[2];
    dir[3] = velocity[3];
    vecNormalizeToLength_Metropolis(1.0f, dir, dir);

    *(long long *)(moby + MOBY_RMTX) = *(long long *)&dir[0];
    *(long long *)(moby + MOBY_RMTX + 8) = *(long long *)&dir[2];
    vecCross_Metropolis((float *)(moby + MOBY_RMTX + 16),
                        (float *)(moby + MOBY_RMTX),
                        (float *)(moby + MOBY_RMTX + 32));
    vecCross_Metropolis((float *)(moby + MOBY_RMTX + 32),
                        (float *)(moby + MOBY_RMTX + 16),
                        (float *)(moby + MOBY_RMTX));

    *(short *)(pvar + 16) = (short)f2;
    *(void **)(pvar + 20) = sourceMoby;
    *(long long *)(pvar + 0) = *(long long *)&velocity[0];
    *(long long *)(pvar + 8) = *(long long *)&velocity[2];
    *(float *)(pvar + 24) = f0;
    *(float *)(pvar + 32) = f3;
    *(float *)(pvar + 28) = f1;
    *(float *)(pvar + 40) = f4;
    *(float *)(pvar + 44) = f5;
    *(short *)(pvar + 18) = 0;

    if (stateSource != 0) {
        stateObj = (unsigned char *)mobyGetPVarStateObject_Metropolis(stateSource);
        *(unsigned short *)(moby + MOBY_MODE_BITS) |= 0x100;
        if (stateObj != 0) {
            *(unsigned short *)(stateObj + STATE_OBJ_FLAGS) |= 0x80;
            if (stateObj[STATE_OBJ_KIND] == 0) {
                *(void **)(pvar + 36) = stateSource;
            } else {
                *(void **)(pvar + 36) = 0;
            }
        }
    }

    *(float *)(moby + MOBY_SCALE) =
        *(float *)(*(unsigned char **)(moby + MOBY_PCLASS) + CLASS_GSCALE) * 0.5f;

    return moby;
}
