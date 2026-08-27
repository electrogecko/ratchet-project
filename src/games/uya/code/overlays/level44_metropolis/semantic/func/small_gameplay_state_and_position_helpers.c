/* Small gameplay state, configuration, and position helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char *g_matchSetup;                  /* *(void **)0x2417c0 */
extern unsigned char g_ammoPickupConfigTable[];      /* 0x3981e0 */
extern unsigned char *vaSpawnPointsPtr_Metropolis;   /* 0x258680 */
extern unsigned char *vaBEGIN_MOBY_PTR_Metropolis;   /* 0x2485dc */

extern void mobyBuildJointWorldMatrix_Metropolis(
    Moby *moby, int joint, float *outMatrix);
extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaMobyDeleteFunc_Metropolis(Moby *moby);

/* turboSliderGetAimJointPosition_Metropolis  13 instructions
 * contract : build joint 14's world matrix and copy its fourth row to the output
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : moby/output are trusted; retail moves the row with one lq/sq pair
 *
 * ## THE AIM POINT IS MATRIX BYTES 48..63, NOT THE JOINT'S MOBY POSITION
 */
void turboSliderGetAimJointPosition_Metropolis(Moby *moby, float *positionOut)
{
    float matrix[16];

    mobyBuildJointWorldMatrix_Metropolis(moby, 14, matrix);
    *(unsigned long long *)(positionOut + 0) =
        *(const unsigned long long *)(matrix + 12);
    *(unsigned long long *)(positionOut + 2) =
        *(const unsigned long long *)(matrix + 14);
}

/* oClass139fUpdate_Metropolis  21 instructions
 * contract : decrement pvar timer zero; delete when it reports nonzero, otherwise
 *            decrement the independent timer at pvar +4
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : pvar is trusted and the timer helper's special return codes are live
 *
 * ## TIMER +4 IS TOUCHED ONLY WHILE TIMER +0 RETURNS ZERO
 */
void oClass139fUpdate_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;

    if (vaFastDecTimeShort_Metropolis((short *)pvars) != 0) {
        vaMobyDeleteFunc_Metropolis(moby);
    } else {
        vaFastDecTimeShort_Metropolis((short *)(pvars + 4));
    }
}

/* lavaGunInitEffectTexState_Metropolis  26 instructions
 * contract : initialize four texture-state rows, auxiliary zero lanes, and the
 *            packed 0xff90/0x0260 descriptor at +0x80
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : destination must provide at least 0x88 aligned bytes
 *
 * ## ROWS SHARE ZERO/-ONE/ONE COMPONENTS BUT RETAIL STORES THEM OUT OF ORDER
 */
void lavaGunInitEffectTexState_Metropolis(void *stateInput)
{
    unsigned char *state = (unsigned char *)stateInput;

    *(float *)(state + 0x3C) = 1.0f;
    *(unsigned long long *)(state + 0x80) = 0x0000FF9000000260ULL;
    *(float *)(state + 0x14) = -1.0f;
    *(unsigned long long *)(state + 0x70) = 0;
    *(float *)(state + 0x08) = -1.0f;
    *(float *)(state + 0x18) = 1.0f;
    *(float *)(state + 0x28) = -1.0f;
    *(float *)(state + 0x38) = 1.0f;
    *(float *)(state + 0x04) = -1.0f;
    *(float *)(state + 0x24) = 1.0f;
    *(float *)(state + 0x34) = 1.0f;
    *(unsigned int *)(state + 0x00) = 0;
    *(unsigned int *)(state + 0x10) = 0;
    *(unsigned int *)(state + 0x20) = 0;
    *(unsigned int *)(state + 0x30) = 0;
    *(float *)(state + 0x0C) = 1.0f;
    *(float *)(state + 0x1C) = 1.0f;
    *(float *)(state + 0x2C) = 1.0f;
}

/* ammoPickupFindConfigByOClass_Metropolis  27 instructions
 * contract : walk 24-byte pickup configuration records until matching oClass or
 *            the first-word -1 sentinel, returning the record or null
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the table must contain a sentinel; oClass is compared as a full word
 *
 * ## THE SENTINEL OCCUPIES THE SAME FIRST WORD AS EACH RECORD'S OCLASS
 */
void *ammoPickupFindConfigByOClass_Metropolis(int oClass)
{
    unsigned char *entry = g_ammoPickupConfigTable;

    while (*(int *)entry != -1) {
        if (*(int *)entry == oClass)
            return entry;
        entry += 0x18;
    }
    return 0;
}

/* jumpPadGetLaunchTargetPosition_Metropolis  26 instructions
 * contract : copy a spawn-point or linked-moby target quad, then clamp its z lane
 *            upward to the jump pad's own z
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : pvar indices and both global bases are trusted; retail qword-copies
 *            the selected target and NaN z values bypass the clamp
 *
 * ## PVAR +4 OF -1 SELECTS SPAWN INDEX +0; OTHERWISE IT SELECTS A MOBY INDEX
 */
void jumpPadGetLaunchTargetPosition_Metropolis(Moby *moby, float *positionOut)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    int linkedMobyIndex = *(int *)(pvars + 4);
    const unsigned char *source;

    if (linkedMobyIndex == -1) {
        source = vaSpawnPointsPtr_Metropolis +
            *(int *)(pvars + 0) * 0x80 + 0x30;
    } else {
        source = vaBEGIN_MOBY_PTR_Metropolis +
            linkedMobyIndex * 0x100 + 0x10;
    }
    *(unsigned long long *)(positionOut + 0) =
        *(const unsigned long long *)(source + 0);
    *(unsigned long long *)(positionOut + 2) =
        *(const unsigned long long *)(source + 8);
    if (positionOut[2] < moby->position[2])
        positionOut[2] = moby->position[2];
}

/* ammoPickupIsEnabledForMatchMode_Metropolis  27 instructions
 * contract : enable pvar mode zero universally and modes one/two/three only for
 *            match setup modes zero/one/two respectively
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : moby, pvar, and match-setup pointer are trusted
 *
 * ## PICKUP MODE IS PVAR +0X0C; MATCH MODE IS SETUP +0X180
 */
int ammoPickupIsEnabledForMatchMode_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    int pickupMode = *(int *)(pvars + 0x0C);
    int matchMode;

    if (pickupMode == 0)
        return 1;
    matchMode = *(int *)(g_matchSetup + 0x180);
    if (pickupMode == 1 && matchMode == 0)
        return 1;
    if (pickupMode == 2 && matchMode == 1)
        return 1;
    if (pickupMode == 3 && matchMode == 2)
        return 1;
    return 0;
}
