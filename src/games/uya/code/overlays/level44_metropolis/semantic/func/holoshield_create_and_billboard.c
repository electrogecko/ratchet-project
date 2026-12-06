/* Holoshield creation and layered billboard-burst rendering.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

extern Moby *vaMobyCreateFunc_Metropolis(int oClass, int pvarSize);
extern float randomAngleRadians_Metropolis(void);
extern void vecNormalizeToLength_Metropolis(
    float length, float *out, const float *in);
extern void guiResolvePlayerRelativeVector_Metropolis(
    void *player, const float *position, float *outVector);
extern float angleAddWrapPi_Metropolis(float angle, float delta);
extern void vaDrawBillboardQuad_Metropolis(
    const float *position, int textureIndex, unsigned int color, int enabled,
    float scale, float offset, float angle);

typedef struct HoloshieldQword {
    unsigned int word[4];
} HoloshieldQword;

#define HOLO_PTR(base, offset) \
    (*(void **)((unsigned char *)(base) + (offset)))
#define HOLO_I32(base, offset) \
    (*(int *)((unsigned char *)(base) + (offset)))
#define HOLO_F32(base, offset) \
    (*(float *)((unsigned char *)(base) + (offset)))
#define HOLO_U16(base, offset) \
    (*(unsigned short *)((unsigned char *)(base) + (offset)))
#define HOLO_U8(base, offset) \
    (*(unsigned char *)((unsigned char *)(base) + (offset)))

static void holoshieldCopyQword(void *destination, const void *source)
{
    *(HoloshieldQword *)destination = *(const HoloshieldQword *)source;
}

/* holoshieldCreate_Metropolis  115 instructions
 * contract : allocate and initialize an oClass-10a9 shield from owner/player,
 *            spawn pose/vector, scalar, and initial collision-mode flag
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : six effective inputs use f12/a0-a3/t0; the player pointer is
 *            dereferenced for its moby before retail's later null test
 *
 * ## THE RECOVERED INPUTS ARE SCALAR, PARENT, PLAYER, POSITION, VECTOR, MODE
 * Mode zero selects state zero; nonzero selects state one. The input position
 * becomes moby +0x10, the vector becomes pVar +0x00, scalar becomes +0x28,
 * player becomes +0x2c, and parent becomes moby +0xb8.
 *
 * ## PVAR SEEDS TWO VERY SMALL MATRIX-ROW LENGTHS
 * +0x10 gets a random angle, +0x14 zero, +0x18 0.005, +0x1c 0.01, +0x24 -1,
 * and +0x30 30. Player-moby matrix rows are copied, then rows one/two normalize
 * to those two lengths. Class scale is multiplied by 3.25; opacity is 20 and
 * mode bits 0x100/4 are set while collision pointer +0x98 is cleared.
 *
 * Player-relative vector +0x60 is resolved from the spawn position and
 * normalized to 1/300. Byte +0x70 records whether player short +0x2d8 is
 * nonzero. The nominal null-player branch exists only here, after earlier
 * player +0x2524 dereferences, and is preserved as a documented retail defect.
 */
Moby *holoshieldCreate_Metropolis(
    float scalar, Moby *parent, void *playerPointer,
    const float *position, const float *vector, int mode)
{
    unsigned char *player = (unsigned char *)playerPointer;
    Moby *shield = vaMobyCreateFunc_Metropolis(0x10A9, 0x80);
    unsigned char *pvars;
    Moby *playerMoby;
    float classScale;

    if (shield == 0) {
        return 0;
    }

    pvars = (unsigned char *)shield->pVar;
    HOLO_U8(shield, 0x30) = 0xFF;
    *(unsigned short *)((unsigned char *)shield + 0x32) = 0x00FF;
    shield->state = mode == 0 ? 0 : 1;
    holoshieldCopyQword(shield->position, position);
    holoshieldCopyQword(pvars + 0x00, vector);
    HOLO_F32(pvars, 0x10) = randomAngleRadians_Metropolis();
    HOLO_I32(pvars, 0x14) = 0;
    HOLO_F32(pvars, 0x18) = 0.005f;
    HOLO_F32(pvars, 0x1C) = 0.01f;
    HOLO_I32(pvars, 0x24) = -1;
    HOLO_F32(pvars, 0x28) = scalar;
    HOLO_PTR(pvars, 0x2C) = player;
    HOLO_I32(pvars, 0x30) = 30;

    classScale = HOLO_F32(shield->pClass, 0x24);
    shield->opacity = 20;
    shield->modeBits |= 0x0100;
    shield->pParent = parent;
    shield->scale = classScale * 3.25f;

    playerMoby = (Moby *)HOLO_PTR(player, 0x2524);
    holoshieldCopyQword(&shield->rMtx[0], &playerMoby->rMtx[0]);
    holoshieldCopyQword(&shield->rMtx[4], &playerMoby->rMtx[4]);
    holoshieldCopyQword(&shield->rMtx[8], &playerMoby->rMtx[8]);
    vecNormalizeToLength_Metropolis(
        HOLO_F32(pvars, 0x18), &shield->rMtx[4], &shield->rMtx[4]);
    vecNormalizeToLength_Metropolis(
        HOLO_F32(pvars, 0x1C), &shield->rMtx[8], &shield->rMtx[8]);

    HOLO_PTR(shield, 0x98) = 0;
    shield->modeBits |= 4;
    HOLO_U8(pvars, 0x70) =
        player != 0 && *(short *)(player + 0x2D8) != 0;
    guiResolvePlayerRelativeVector_Metropolis(
        player, shield->position, (float *)(pvars + 0x60));
    vecNormalizeToLength_Metropolis(
        0.0033333334f, (float *)(pvars + 0x60),
        (float *)(pvars + 0x60));
    return shield;
}

/* holoshieldDrawBillboardBurst_Metropolis  121 instructions
 * contract : advance pVar +0x10 by one degree and draw six layered billboard
 *            quads at the shield position
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : billboard helper carries scale/offset/angle in f12-f14; all calls
 *            trust the pVar after only the explicit null gate
 *
 * ## STATES FE/FD AND NULL INPUTS ARE SILENT
 * Otherwise phase wraps after adding pi/180. The first three layers wrap angles
 * `phase*2.5`, `-phase*1.5`, and `phase`; the paired texture-0x31 layers use raw
 * +/-phase*0.5. All six use offset 0.08.
 *
 * Layers are `(scale,texture,color)`:
 * `(0.5,0x39,0x40505050)`, `(0.5,0x2a,0x207f2040)`,
 * `(0.5,0x2c,0x207f2040)`, `(0.36,0x31,0x20ff7f00)`,
 * `(0.36,0x31,0x0020ff7f)`, and a random-angle
 * `(0.11,0x2f,0x507f7f7f)`.
 */
void holoshieldDrawBillboardBurst_Metropolis(Moby *moby)
{
    unsigned char *pvars;
    float phase;
    float angle;

    if (moby == 0 || (unsigned char)moby->state == 0xFE ||
        (unsigned char)moby->state == 0xFD) {
        return;
    }
    pvars = (unsigned char *)moby->pVar;
    if (pvars == 0) {
        return;
    }

    phase = angleAddWrapPi_Metropolis(
        HOLO_F32(pvars, 0x10), 0.017453292f);
    HOLO_F32(pvars, 0x10) = phase;

    angle = angleAddWrapPi_Metropolis(phase * 2.5f, 0.0f);
    vaDrawBillboardQuad_Metropolis(
        moby->position, 0x39, 0x40505050u, 1,
        0.5f, 0.08f, angle);
    angle = angleAddWrapPi_Metropolis(-phase * 1.5f, 0.0f);
    vaDrawBillboardQuad_Metropolis(
        moby->position, 0x2A, 0x207F2040u, 1,
        0.5f, 0.08f, angle);
    angle = angleAddWrapPi_Metropolis(phase, 0.0f);
    vaDrawBillboardQuad_Metropolis(
        moby->position, 0x2C, 0x207F2040u, 1,
        0.5f, 0.08f, angle);
    vaDrawBillboardQuad_Metropolis(
        moby->position, 0x31, 0x20FF7F00u, 1,
        0.36f, 0.08f, phase * 0.5f);
    vaDrawBillboardQuad_Metropolis(
        moby->position, 0x31, 0x0020FF7Fu, 1,
        0.36f, 0.08f, phase * -0.5f);
    vaDrawBillboardQuad_Metropolis(
        moby->position, 0x2F, 0x507F7F7Fu, 1,
        0.11f, 0.08f, randomAngleRadians_Metropolis());
}
