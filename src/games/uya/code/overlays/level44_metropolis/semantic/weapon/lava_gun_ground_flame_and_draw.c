/* Lava-gun top-level draw and ground-flame slot lifecycle.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

extern int *D_2412A0;

extern int fastBsphereCheck_Metropolis(float radius, const float *position);
extern void vaVU0_addGSRegister_Metropolis(
    unsigned int registerId, unsigned long long value);
extern void lavaGunDrawFlameRibbonPass_Metropolis(
    float scale, Moby *moby, unsigned int color, int mode);
extern void lavaGunDrawMuzzleGlowPass_Metropolis(
    float scale, Moby *moby, const float *position, unsigned int color);
extern void lavaGunDrawGroundFlameSlots_Metropolis(Moby *moby);
extern void lavaGunInitGroundFlameQuadState_Metropolis(void *state);
extern float randomFloatRange_Metropolis(float minimum, float maximum);
extern int randomNext_Metropolis(void);
extern float dampFloatTowardTargetWithSnap_Metropolis(
    float target, float springGain, float damping, float maxVelocity,
    float *value, float *velocity);
extern int vaFastDecTimeInt_Metropolis(int *timer);
extern void lavaGunInitEffectTexState_Metropolis(void *state);
extern unsigned long long vaGetEffectTex_Metropolis(int textureIndex);
extern float vaFastArcTan_Metropolis(float y, float x);
extern float vecLength3_Metropolis(const float *vector);
extern void matrixFromEuler4x4_Metropolis(
    float *outMatrix, const float *rotation);
extern void vecScale_Metropolis(float scale, float *out, const float *in);
extern void vaFastDrawQuadReal_Metropolis(
    void *state, const float *matrix, int flags);

#define LG_U8(base, offset) \
    (*(unsigned char *)((unsigned char *)(base) + (offset)))
#define LG_I32(base, offset) \
    (*(int *)((unsigned char *)(base) + (offset)))
#define LG_U32(base, offset) \
    (*(unsigned int *)((unsigned char *)(base) + (offset)))
#define LG_F32(base, offset) \
    (*(float *)((unsigned char *)(base) + (offset)))
#define LG_PTR(base, offset) \
    (*(void **)((unsigned char *)(base) + (offset)))
#define LG_U64(base, offset) \
    (*(unsigned long long *)((unsigned char *)(base) + (offset)))

static void lavaGunCopyVector(void *destination, const void *source)
{
    float *out = (float *)destination;
    const float *in = (const float *)source;

    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = in[3];
}

/* lavaGunDrawCallback_Metropolis  77 instructions
 * contract : cull and draw all live lava-gun ribbon, muzzle, and ground effects
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : render-count pointer and pvar effect storage are trusted after live checks
 *
 * Multi-view rendering performs a radius-96 sphere check at moby position with W=25.
 * The callback brackets its passes with GS register 0x47 values 0x53001/0x5360b,
 * always draws the flame ribbon and ground slots, and emits two muzzle-glow scales only
 * when pvar +0x40 is nonzero.
 */
void lavaGunDrawCallback_Metropolis(Moby *moby)
{
    unsigned char *pvars;

    if (moby == 0 || moby->oClass != 0x10A4 ||
        LG_U8(moby, 0x20) == 0xFEu || LG_U8(moby, 0x20) == 0xFDu ||
        moby->pVar == 0)
        return;
    pvars = (unsigned char *)moby->pVar;

    if (*D_2412A0 >= 2) {
        float sphere[4];

        lavaGunCopyVector(sphere, moby->position);
        sphere[3] = 25.0f;
        if (fastBsphereCheck_Metropolis(96.0f, sphere) < 0)
            return;
    }

    vaVU0_addGSRegister_Metropolis(0x47, 0x53001ULL);
    lavaGunDrawFlameRibbonPass_Metropolis(
        0.05f, moby, 0x7F7F7F7Fu, 0x4B);
    if (LG_F32(pvars, 0x40) != 0.0f) {
        lavaGunDrawMuzzleGlowPass_Metropolis(
            0.25f, moby, (float *)(pvars + 0x10), 0x7F10307Fu);
        lavaGunDrawMuzzleGlowPass_Metropolis(
            0.5f, moby, (float *)(pvars + 0x10), 0x3F08183Fu);
    }
    lavaGunDrawGroundFlameSlots_Metropolis(moby);
    vaVU0_addGSRegister_Metropolis(0x47, 0x5360BULL);
}

/* lavaGunActivateGroundFlameSlot_Metropolis  163 instructions
 * contract : initialize the first inactive one of ten ground-flame slots
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : slot base, four input vectors, quad templates, and random source are trusted
 *
 * Each 0x530-byte slot contains two 0x90-byte state pairs. Both pairs are reset,
 * scaled by independent random [0.3,0.5] and [0.9,1] factors, and their selected
 * lanes receive an additional 0.4 scale. Two particles get xy jitter +/-0.1,
 * vertical phase rates [-0.02,-0.01], phases [-7.99,0], and signed random %2.
 */
void lavaGunActivateGroundFlameSlot_Metropolis(
    Moby *moby, const float *position, const float *slotVector,
    const float *secondaryVector)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    int slotIndex;

    for (slotIndex = 0; slotIndex < 10; ++slotIndex) {
        unsigned char *slots = (unsigned char *)LG_PTR(pvars, 0x60);
        unsigned char *slot = slots + slotIndex * 0x530;
        int part;

        if (LG_I32(slot, 0x514) != 0)
            continue;
        for (part = 0; part < 2; ++part) {
            unsigned char *partState = slot + part * 0x90;
            float scale;

            lavaGunInitGroundFlameQuadState_Metropolis(
                slot + 0x2A0 + part * 0x90);
            lavaGunInitGroundFlameQuadState_Metropolis(
                slot + 0x060 + part * 0x90);

            scale = randomFloatRange_Metropolis(0.3f, 0.5f);
            LG_F32(partState, 0x64) *= scale;
            LG_F32(partState, 0x74) *= scale;
            LG_F32(partState, 0x84) *= scale;
            LG_F32(partState, 0x94) *= scale;

            scale = randomFloatRange_Metropolis(0.9f, 1.0f);
            LG_F32(partState, 0x78) *= scale;
            LG_F32(partState, 0x98) *= scale;
            LG_F32(partState, 0x74) *= 0.4f;
            LG_F32(partState, 0x94) *= 0.4f;

            LG_F32(slot, 0x20 + part * 0x10) = position[0] +
                randomFloatRange_Metropolis(-0.1f, 0.1f);
            LG_F32(slot, 0x24 + part * 0x10) = position[1] +
                randomFloatRange_Metropolis(-0.1f, 0.1f);
            LG_F32(slot, 0x28 + part * 0x10) = position[2];
            LG_F32(slot, 0x2C + part * 0x10) = 1.0f;
            LG_F32(slot, 0x4F0 + part * 4) =
                randomFloatRange_Metropolis(-0.02f, -0.01f);
            LG_F32(slot, 0x500 + part * 4) =
                randomFloatRange_Metropolis(-7.99f, 0.0f);
            LG_I32(slot, 0x4E0 + part * 4) =
                randomNext_Metropolis() % 2;
        }

        LG_I32(slot, 0x510) = 0;
        LG_I32(slot, 0x514) = 1;
        LG_I32(slot, 0x518) = 0;
        LG_I32(slot, 0x51C) = 0;
        lavaGunCopyVector(slot + 0x10, secondaryVector);
        lavaGunCopyVector(slot + 0x00, slotVector);
        return;
    }
}

/* lavaGunUpdateGroundFlameSlotFades_Metropolis  107 instructions
 * contract : advance two wrapped phases and the three-state fade lifecycle per slot
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : pvar slot pointer and exact float equality after the shared snap are trusted
 *
 * Active slots add rates +0x4f0 to phases +0x500, wrapping only values <=-8 by +8.
 * State zero springs to 0.5 then enters a 60-tick hold (state two); expired holds enter
 * state one, which springs to zero and clears the active flag on exact snap.
 */
void lavaGunUpdateGroundFlameSlotFades_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    int slotIndex;

    for (slotIndex = 0; slotIndex < 10; ++slotIndex) {
        unsigned char *slots = (unsigned char *)LG_PTR(pvars, 0x60);
        unsigned char *slot = slots + slotIndex * 0x530;
        int part;
        int state;

        if (LG_I32(slot, 0x514) != 1)
            continue;
        for (part = 0; part < 2; ++part) {
            float phase = LG_F32(slot, 0x500 + part * 4) +
                LG_F32(slot, 0x4F0 + part * 4);

            LG_F32(slot, 0x500 + part * 4) = phase;
            if (phase <= -8.0f)
                LG_F32(slot, 0x500 + part * 4) = phase + 8.0f;
        }

        state = LG_I32(slot, 0x518);
        if (state == 0) {
            dampFloatTowardTargetWithSnap_Metropolis(
                0.5f, 0.002f, 0.0002f, 0.02f,
                (float *)(slot + 0x510), (float *)(slot + 0x51C));
            if (LG_F32(slot, 0x510) == 0.5f) {
                LG_I32(slot, 0x520) = 60;
                LG_I32(slot, 0x518) = 2;
            }
        } else if (state == 1) {
            dampFloatTowardTargetWithSnap_Metropolis(
                0.0f, 0.002f, 0.0002f, 0.02f,
                (float *)(slot + 0x510), (float *)(slot + 0x51C));
            if (LG_F32(slot, 0x510) == 0.0f)
                LG_I32(slot, 0x514) = 0;
        } else if (vaFastDecTimeInt_Metropolis(
                       (int *)(slot + 0x520)) != 0) {
            LG_I32(slot, 0x518) = 1;
        }
    }
}

/* lavaGunDrawGroundFlameBillboardPass_Metropolis  91 instructions
 * contract : build one textured oriented quad and submit it at the supplied scale
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : effect texture, renderer state layout, direction, and color are trusted
 *
 * ## A0 IS AN UNUSED 64-BIT CONTEXT; A1/A2/A3 ARE POSITION/DIRECTION/COLOR
 * Direction produces Z=atan2(x,y) and Y=-atan2(length3,z). The initialized quad's
 * four vectors are scaled in place, position W is forced to one, and the exact GS
 * texture/blend state is submitted through vaFastDrawQuadReal.
 */
void lavaGunDrawGroundFlameBillboardPass_Metropolis(
    float scale, unsigned long long unusedContext, const float *position,
    const float *direction, unsigned int color)
{
    unsigned char state[0xE0];
    float *rotation = (float *)(state + 0xD0);
    float *matrix = (float *)(state + 0x90);
    float *drawPosition = (float *)(state + 0xC0);
    int vertex;

    (void)unusedContext;
    lavaGunInitEffectTexState_Metropolis(state);
    LG_I32(state, 0x50) = 0;
    LG_I32(state, 0x54) = 0;
    LG_I32(state, 0x58) = 0;
    LG_F32(state, 0x5C) = 1.0f;
    LG_F32(state, 0x60) = 1.0f;
    LG_I32(state, 0x64) = 0;
    LG_F32(state, 0x68) = 1.0f;
    LG_F32(state, 0x6C) = 1.0f;
    LG_U64(state, 0x70) = 0;
    LG_U64(state, 0x78) = vaGetEffectTex_Metropolis(0x0B);
    LG_U64(state, 0x80) = 0x0000FF9000000260ULL;
    LG_U64(state, 0x88) = 0x0000008000000048ULL;
    LG_U32(state, 0x40) = color;
    LG_U32(state, 0x44) = color;
    LG_U32(state, 0x48) = color;
    LG_U32(state, 0x4C) = color;

    rotation[0] = 0.0f;
    rotation[1] = -vaFastArcTan_Metropolis(
        vecLength3_Metropolis(direction), direction[2]);
    rotation[2] = vaFastArcTan_Metropolis(direction[0], direction[1]);
    rotation[3] = 0.0f;
    matrixFromEuler4x4_Metropolis(matrix, rotation);
    drawPosition[0] = position[0];
    drawPosition[1] = position[1];
    drawPosition[2] = position[2];
    drawPosition[3] = 1.0f;
    for (vertex = 0; vertex < 4; ++vertex)
        vecScale_Metropolis(
            scale, (float *)(state + vertex * 0x10),
            (float *)(state + vertex * 0x10));
    vaFastDrawQuadReal_Metropolis(state, matrix, 0);
}
