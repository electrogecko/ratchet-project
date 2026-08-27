/* Holoshield-weapon aim-line rendering and outgoing event-payload patching.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

extern unsigned int D_247020[2];

extern void guiResolvePlayerRelativeVector_Metropolis(
    void *player, const float *origin, float *outVector);
extern float vecDot3_Metropolis(const float *first, const float *second);
extern void gfxDrawWorldSpaceLineEffect_Metropolis(
    float scale, const float *start, const float *direction,
    const unsigned int *colors, int flags);
extern unsigned short playerGetGuardedWeaponAmmo_Metropolis(
    void *player, int weaponIndex);
extern void mobyGetJointWorldPosition_Metropolis(
    Moby *moby, int joint, float *outPosition);
extern float angleAddWrapPi_Metropolis(float angle, float delta);
extern float randomAngleRadians_Metropolis(void);
extern void vaDrawBillboardQuad_Metropolis(
    const float *position, int texture, unsigned int color, int flags,
    float scale, float floatLane13, float angle);
extern float vecLength_Metropolis(const float *vector);
extern void vecNormalizeToLength_Metropolis(
    float length, float *out, const float *in);

#define HWP32(base, offset) (*(int *)((unsigned char *)(base) + (offset)))
#define HWPF(base, offset)  (*(float *)((unsigned char *)(base) + (offset)))
#define HWPP(base, offset)  (*(void **)((unsigned char *)(base) + (offset)))
#define HWPU8(base, offset) (*(unsigned char *)((unsigned char *)(base) + (offset)))

/* holoshieldWeaponDrawAimLine_Metropolis  192 instructions
 * contract : select aim-line style and draw the live owner's trace/muzzle billboards
 * confidence: high
 * matchable: NO -- retail uses unaligned 64-bit and qword stack transfers
 * risks    : owner player, local moby, pvar vectors, and billboard backend are
 *            trusted after the routine's explicit outer pointer/state guards
 *
 * The pvar begins with origin/direction vectors; owner is +0x50. Dot <=0.9 selects
 * the copied two-color style, including ordered/NaN behavior. The trace additionally
 * requires +0x44 and an active owner. Six muzzle quads require guarded ammo, a local
 * moby with mode bit zero clear, and player short +0x2488 zero. Raw ABI restores
 * every billboard's otherwise dropped f13=0 and f14 angle lane.
 */
void holoshieldWeaponDrawAimLine_Metropolis(Moby *moby)
{
    unsigned char *pvars;
    unsigned char *player;

    if (moby == 0 || moby->oClass != 0x10A5 ||
        (unsigned char)moby->state == 0xFE ||
        (unsigned char)moby->state == 0xFD || moby->pVar == 0) {
        return;
    }
    pvars = (unsigned char *)moby->pVar;
    player = (unsigned char *)HWPP(pvars, 0x50);
    {
        float relative[4];
        unsigned int colors[2];
        float dot;

        guiResolvePlayerRelativeVector_Metropolis(
            player, (const float *)pvars, relative);
        dot = vecDot3_Metropolis((const float *)(pvars + 0x10), relative);
        HWP32(pvars, 0x48) = dot <= 0.9f ? 0 : 1;
        colors[0] = D_247020[0];
        colors[1] = D_247020[1];

        if (HWP32(pvars, 0x44) != 0 && HWPU8(player, 0x1A14) != 0) {
            gfxDrawWorldSpaceLineEffect_Metropolis(
                1.0f, (const float *)pvars,
                (const float *)(pvars + 0x10),
                HWP32(pvars, 0x48) == 0 ? colors : 0, 1);
        }
    }

    if (playerGetGuardedWeaponAmmo_Metropolis(player, -1) != 0) {
        Moby *playerMoby = (Moby *)HWPP(player, 0x2524);

        if (playerMoby != 0 &&
            ((((unsigned char)playerMoby->modeBits ^ 1u) & 1u) != 0) &&
            *(short *)(player + 0x2488) == 0) {
            float jointPosition[4];
            float phase;
            float angle;

            mobyGetJointWorldPosition_Metropolis(moby, 1, jointPosition);
            phase = angleAddWrapPi_Metropolis(
                HWPF(pvars, 0x54), 0.017453292f);
            HWPF(pvars, 0x54) = phase;

            angle = angleAddWrapPi_Metropolis(phase * 2.5f, 0.0f);
            vaDrawBillboardQuad_Metropolis(
                jointPosition, 0x39, 0x50505050u, 1,
                0.25f, 0.0f, angle);
            angle = angleAddWrapPi_Metropolis(-phase * 1.5f, 0.0f);
            vaDrawBillboardQuad_Metropolis(
                jointPosition, 0x2A, 0x307F2040u, 1,
                0.25f, 0.0f, angle);
            angle = angleAddWrapPi_Metropolis(phase, 0.0f);
            vaDrawBillboardQuad_Metropolis(
                jointPosition, 0x2C, 0x307F2040u, 1,
                0.25f, 0.0f, angle);
            vaDrawBillboardQuad_Metropolis(
                jointPosition, 0x31, 0x30FF7F00u, 1,
                0.18f, 0.0f, phase * 0.5f);
            vaDrawBillboardQuad_Metropolis(
                jointPosition, 0x31, 0x0030FF7Fu, 1,
                0.18f, 0.0f, phase * -0.5f);
            vaDrawBillboardQuad_Metropolis(
                jointPosition, 0x2F, 0x607F7F7Fu, 1,
                0.06f, 0.0f, randomAngleRadians_Metropolis());
        }
    }
}

/* holoshieldWeaponPatchEventPayload_Metropolis  64 instructions
 * contract : encode owner state and optionally clamp/copy the outgoing aim vector
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : packet size is trusted; player +0x44ed/+0x44ee meanings remain opaque
 *
 * Active owners encode (+0x44ed + one, or +two when +0x44ee==3) modulo 256
 * into bits 8..15, and (+0x44ee+1) modulo four into bits 0..1. That word is
 * written for every active owner. Packet type eight additionally clamps the pvar
 * +0x20 vector to length 1/3 in place and copies only XYZ to +0x18..+0x20.
 */
void holoshieldWeaponPatchEventPayload_Metropolis(
    Moby *moby, void *eventPacket)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    unsigned char *player = (unsigned char *)HWPP(pvars, 0x50);
    unsigned char *packet = (unsigned char *)eventPacket;

    if (player != 0 && HWPU8(player, 0x1A14) != 0) {
        unsigned int first = HWPU8(player, 0x44ED) +
            (HWPU8(player, 0x44EE) == 3 ? 2u : 1u);
        unsigned int second = HWPU8(player, 0x44EE) + 1u;

        HWP32(packet, 8) =
            (int)(((first & 0xFFu) << 8) | (second & 3u));
        if (packet[3] == 8) {
            float *aimDirection = (float *)(pvars + 0x20);

            if (vecLength_Metropolis(aimDirection) > 0.33333334f) {
                vecNormalizeToLength_Metropolis(
                    0.33333334f, aimDirection, aimDirection);
            }
            *(float *)(packet + 0x18) = aimDirection[0];
            *(float *)(packet + 0x1C) = aimDirection[1];
            *(float *)(packet + 0x20) = aimDirection[2];
        }
    }
}
