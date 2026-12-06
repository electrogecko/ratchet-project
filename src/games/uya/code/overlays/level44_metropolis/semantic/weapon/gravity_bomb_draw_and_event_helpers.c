/* Gravity-bomb draw gates, target line, and shot-event payload patching
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int g_localPlayerIndex_Metropolis; /* 0x241298 */

extern int mobyValidateOClassEffectHandle_Metropolis(
    int oClass, int effectHandle);
extern void vaMobyDeleteFunc_Metropolis(Moby *moby);
extern int fastBsphereCheck_Metropolis(float radius, const float *position);
extern void gravityBombOClass1091DrawPassA_Metropolis(Moby *moby);
extern void gravityBombOClass1091DrawPassB_Metropolis(Moby *moby);
extern void gfxDrawWorldSpaceLineEffect_Metropolis(
    float scale, const float *start, const float *end,
    void *effectTexture, int enabled);
extern int vaGuberGetUID_Metropolis(Moby *moby);

typedef union GravityBombProbe {
    float lanes[4];
    unsigned long long halves[2];
} GravityBombProbe;

/* gravityBombShot2Draw_Metropolis  31 instructions
 * contract : validate a live shot-two moby's pvar effect handle, deleting on
 *            failure; success only copies position to a dead local and sets w=2
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : pvar and handle are trusted; the successful path's dead stores are
 *            observable only in retail stack traffic
 *
 * ## DESPITE ITS NAME, SUCCESS CALLS NO DRAW ROUTINE
 */
void gravityBombShot2Draw_Metropolis(Moby *moby)
{
    unsigned char *pvars;

    if (moby == 0 || (unsigned char)moby->state == 0xFEu ||
        (unsigned char)moby->state == 0xFDu) {
        return;
    }
    pvars = (unsigned char *)moby->pVar;
    if (pvars == 0)
        return;
    if (mobyValidateOClassEffectHandle_Metropolis(
            moby->oClass, *(int *)(pvars + 0x28)) == 0) {
        vaMobyDeleteFunc_Metropolis(moby);
    } else {
        volatile GravityBombProbe deadProbe;

        deadProbe.halves[0] = *(const unsigned long long *)(moby->position + 0);
        deadProbe.halves[1] = *(const unsigned long long *)(moby->position + 2);
        deadProbe.lanes[3] = 2.0f;
    }
}

/* gravityBombOClass1091DrawCallback_Metropolis  35 instructions
 * contract : validate pvar effect handle, delete on failure, otherwise sphere-test
 *            position with local w=2 and run draw passes A then B when visible
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : moby/pvar are trusted; retail qword-copies the probe local
 *
 * ## FAST BOUNDING-SPHERE RESULT -1 ALONE SUPPRESSES BOTH PASSES
 */
void gravityBombOClass1091DrawCallback_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    GravityBombProbe probe;

    if (pvars == 0)
        return;
    if (mobyValidateOClassEffectHandle_Metropolis(
            moby->oClass, *(int *)(pvars + 0x28)) == 0) {
        vaMobyDeleteFunc_Metropolis(moby);
        return;
    }
    probe.halves[0] = *(const unsigned long long *)(moby->position + 0);
    probe.halves[1] = *(const unsigned long long *)(moby->position + 2);
    probe.lanes[3] = 2.0f;
    if (fastBsphereCheck_Metropolis(200.0f, probe.lanes) == -1)
        return;
    gravityBombOClass1091DrawPassA_Metropolis(moby);
    gravityBombOClass1091DrawPassB_Metropolis(moby);
}

/* gravityBombLauncherDrawTargetLine_Metropolis  31 instructions
 * contract : draw a unit-scale start/end line only for a live launcher owned by
 *            the current local player and carrying a nonzero active-line word
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : pvar/player pointers are trusted after explicit null gates
 *
 * ## START IS PVAR +0; END IS +0X10; ACTIVE WORD IS +0X34
 */
void gravityBombLauncherDrawTargetLine_Metropolis(Moby *moby)
{
    unsigned char *pvars;
    unsigned char *ownerPlayer;

    if (moby == 0 || (unsigned char)moby->state == 0xFEu ||
        (unsigned char)moby->state == 0xFDu) {
        return;
    }
    pvars = (unsigned char *)moby->pVar;
    if (pvars == 0)
        return;
    ownerPlayer = *(unsigned char **)(pvars + 0x40);
    if (ownerPlayer == 0 || ownerPlayer[0x24C9] != g_localPlayerIndex_Metropolis)
        return;
    if (*(int *)(pvars + 0x34) == 0)
        return;
    gfxDrawWorldSpaceLineEffect_Metropolis(
        1.0f, (const float *)(pvars + 0x00),
        (const float *)(pvars + 0x10), 0, 1);
}

/* gravityBombLauncherPatchShotEventPayload_Metropolis  48 instructions
 * contract : for packet type eight, copy launch direction/start, encode target UID
 *            or -1, and set byte2 bit7 for a qualifying owner without a target
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : packet is trusted for 36 writable bytes; pvar/player/target are trusted
 *
 * ## OWNER +0X2D8 AFFECTS BIT SEVEN ONLY ON THE NULL-TARGET ARM
 */
void gravityBombLauncherPatchShotEventPayload_Metropolis(
    Moby *moby, void *packetInput)
{
    unsigned char *packet = (unsigned char *)packetInput;
    unsigned char *pvars;
    Moby *target;

    if (packet[3] != 8)
        return;
    pvars = (unsigned char *)moby->pVar;
    *(float *)(packet + 0x18) = *(float *)(pvars + 0x20);
    *(float *)(packet + 0x1C) = *(float *)(pvars + 0x24);
    *(float *)(packet + 0x20) = *(float *)(pvars + 0x28);

    target = *(Moby **)(pvars + 0x44);
    if (target != 0) {
        *(int *)(packet + 8) = vaGuberGetUID_Metropolis(target);
    } else {
        unsigned char *ownerPlayer = *(unsigned char **)(pvars + 0x40);

        if (ownerPlayer != 0 && *(short *)(ownerPlayer + 0x2D8) != 0)
            packet[2] |= 0x80u;
        *(int *)(packet + 8) = -1;
    }

    *(float *)(packet + 0x0C) = *(float *)(pvars + 0x00);
    *(float *)(packet + 0x10) = *(float *)(pvars + 0x04);
    *(float *)(packet + 0x14) = *(float *)(pvars + 0x08);
}
