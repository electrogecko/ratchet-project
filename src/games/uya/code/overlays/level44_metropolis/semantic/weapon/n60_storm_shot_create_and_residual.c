/* N60 Storm shot construction and residual collision visual
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct N60Vec4 {
    float x;
    float y;
    float z;
    float w;
} N60Vec4;

typedef struct N60ResidualProbe {
    N60Vec4 direction;
    Moby *owner;
    int sourceWord;
    unsigned char kind;
    unsigned char mode;
    unsigned short ownerOClass;
    float residualScale;
    int enabled;
} N60ResidualProbe;

extern N60Vec4 D_242AB0;
extern Moby *vaMobyCreateFunc_Metropolis(int oClass, int flags);
extern float randomAngleRadians_Metropolis(void);
extern void soundStopHandlesForOwner_Metropolis(Moby *moby, int mode);
extern void n60StormShotProbeCollision_Metropolis(Moby *shot);
extern void vecNormalizeToLength_Metropolis(
    float length, N60Vec4 *out, const N60Vec4 *in);
extern int vaCollMobysSphereFix_Metropolis(
    float radius, const N60Vec4 *center,
    int flags, Moby *ignoreMoby, const N60ResidualProbe *probe);

/* n60StormShotCreate_Metropolis  69 instructions
 * contract : allocate oClass 0x1095 and seed its parent, position, direction,
 *            owner reference, random phase, flags, scalar, and collision state
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : f12 is the first public scalar despite six independent integer
 *            lanes; guberRef is both retained at pVar +0x28 and dereferenced
 *
 * ## CREATES AND FULLY SEEDS ONE N60 STORM SHOT
 */
Moby *n60StormShotCreate_Metropolis(
    float scalar,
    Moby *parent, void **guberRef,
    const N60Vec4 *position, const N60Vec4 *direction,
    int shotWord, int variantWord)
{
    Moby *shot = vaMobyCreateFunc_Metropolis(0x1095, 0x80);
    unsigned char *pvars;

    if (shot == 0)
        return 0;

    shot->pParent = parent;
    shot->updateDist = (char)0xff;
    shot->drawDist = 0xff;
    shot->state = 0;
    pvars = (unsigned char *)shot->pVar;
    *(N60Vec4 *)shot->position = *position;
    *(N60Vec4 *)(pvars + 0x00) = *direction;
    *(int *)(pvars + 0x1c) = shotWord;
    *(float *)(pvars + 0x10) = randomAngleRadians_Metropolis();
    *(float *)(pvars + 0x18) = scalar;
    *(int *)(pvars + 0x20) = variantWord;
    pvars[0x2c] = 0xbe;
    *(int *)(pvars + 0x14) = 0;
    *(int *)(pvars + 0x24) = 0;
    *(void ***)(pvars + 0x28) = guberRef;
    pvars[0x2d] = 0;
    *(N60Vec4 *)(pvars + 0x40) = *position;

    *(void **)((unsigned char *)shot + 0x98) = 0;
    shot->modeBits = (unsigned short)((shot->modeBits | 0x41) & 0xefff);
    soundStopHandlesForOwner_Metropolis(shot, 1);
    shot->guberMoby = (void *)*guberRef;
    n60StormShotProbeCollision_Metropolis(shot);
    return shot;
}

/* n60StormShotEmitResidualVisualEffect_Metropolis  42 instructions
 * contract : normalize the shared probe direction, assemble a 0x24-byte probe
 *            descriptor, and run a sphere query at the shot position
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : Ghidra misclassified f12 residualScale as an integer argument and
 *            omitted the sphere query's f12 radius lane
 *
 * ## EMITS THE SHOT'S RESIDUAL COLLISION-DRIVEN VISUAL QUERY
 */
void n60StormShotEmitResidualVisualEffect_Metropolis(
    float residualScale, Moby *shot)
{
    unsigned char *pvars = (unsigned char *)shot->pVar;
    N60ResidualProbe probe;

    probe.direction = D_242AB0;
    probe.owner = shot;
    probe.sourceWord = *(int *)(pvars + 0x64);
    probe.residualScale = residualScale;
    probe.enabled = 1;
    vecNormalizeToLength_Metropolis(
        1.0f, &probe.direction, &probe.direction);
    probe.ownerOClass = (unsigned short)shot->oClass;
    probe.direction.w = 5627.925f;
    probe.kind = 3;
    probe.mode = 2;
    vaCollMobysSphereFix_Metropolis(
        *(float *)(pvars + 0x68),
        (const N60Vec4 *)shot->position,
        0, 0, &probe);
}
