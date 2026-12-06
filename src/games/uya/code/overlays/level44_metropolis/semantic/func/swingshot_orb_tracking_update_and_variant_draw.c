/* Swingshot-orb tracking, state update, and oClass-02f6 draw path.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

extern Moby *vaBEGIN_MOBY_PTR_Metropolis;
extern Moby *mobyDynamicEnd_Metropolis;
extern Moby *g_swingshotOrbTracking_Metropolis[128]; /* 0x260e28 */
extern int D_2412A8;
extern int D_242B3C;
extern int D_246B00;
extern float D_246B04;

extern void mobySetColorRgb_Metropolis(
    Moby *moby, int red, int green, int blue);
extern void cameraQueueHeightOffsetPulse_Metropolis(int playerIndex);
extern void mobyEffectMotionGetAxisVector_Metropolis(
    Moby *moby, float *outVector, int axis);
extern void matrixOrientToNegatedVector_Metropolis(
    float *matrix, const float *direction, int preserveScale);
extern int mobyCallOClass09bbHelper18_Metropolis(
    void *moby, const void *position, const void *rotation,
    void *argument, int hiddenT0);
extern float angleAddWrapPi_Metropolis(float angle, float delta);
extern int playerProbeNearestActiveCollisionVolume_Metropolis(
    const float *point, float *outDistanceSquared, float radius);
extern void vaRegisterDrawFunction_Metropolis(
    void (*callback)(Moby *), Moby *moby);
extern void swingshotOrbDrawCallback_Metropolis(Moby *moby);
void swingshotOrbVariant02f6DrawCallback_Metropolis(Moby *moby);
extern float vecLength3_Metropolis(const float *vector);
extern float vaFastArcTan_Metropolis(float y, float x);
extern void matrixFromEuler4x4_Metropolis(
    float *outMatrix, const float *euler);
extern void vecScale_Metropolis(float scale, float *out, const float *in);
extern void metropolisRecoveredDirectCall_00450b28(
    float phase, const float *transform, int texture,
    unsigned int color, int mode, int enabled);

#define SOP32(base, offset) (*(int *)((unsigned char *)(base) + (offset)))
#define SOPF(base, offset)  (*(float *)((unsigned char *)(base) + (offset)))
#define SOPU8(base, offset) (*(unsigned char *)((unsigned char *)(base) + (offset)))

/* swingshotOrbRefreshTracking_Metropolis  74 instructions
 * contract : clear four tracking banks and repopulate the first with class-19c4 mobies
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : dynamic moby bounds are trusted to be 0x100-aligned and ordered
 *
 * Retail clears each 32-pointer bank backwards, snapshots the dynamic end during
 * the fourth loop, then scans the dynamic moby range once. Only the first bank is
 * populated, in address order, to its first free slot; later matches are silently
 * discarded once all 32 entries are occupied.
 */
void swingshotOrbRefreshTracking_Metropolis(void)
{
    Moby *dynamicEnd;
    int bank;

    for (bank = 0; bank < 4; ++bank) {
        int slot;

        for (slot = 31; slot >= 0; --slot) {
            g_swingshotOrbTracking_Metropolis[bank * 32 + slot] = 0;
            if (bank == 3)
                dynamicEnd = mobyDynamicEnd_Metropolis;
        }
    }

    if ((unsigned long)dynamicEnd <=
        (unsigned long)vaBEGIN_MOBY_PTR_Metropolis) {
        return;
    }
    {
        Moby *moby = vaBEGIN_MOBY_PTR_Metropolis;

        for (;;) {
            if (moby->oClass == 0x19C4) {
                int slot;

                if (g_swingshotOrbTracking_Metropolis[0] == 0) {
                    g_swingshotOrbTracking_Metropolis[0] = moby;
                } else {
                    for (slot = 1; slot < 32; ++slot) {
                        if (g_swingshotOrbTracking_Metropolis[slot] == 0) {
                            g_swingshotOrbTracking_Metropolis[slot] = moby;
                            break;
                        }
                    }
                }
            }
            if ((unsigned long)dynamicEnd <=
                (unsigned long)((unsigned char *)moby + 0x100)) {
                return;
            }
            moby = (Moby *)((unsigned char *)moby + 0x100);
        }
    }
}

/* swingshotOrbUpdate_Metropolis  144 instructions
 * contract : initialize/reset orb linkage state and schedule its visible draw path
 * confidence: high
 * matchable: NO -- retail qword-copies the probe position
 * risks    : linked moby indices have no bounds check; a computed linked pointer is
 *            still compared with null even though it is normally base-plus-index
 *
 * Global mode two is an immediate no-op. State zero selects static state one only
 * when the init index is -1 and the optional linked moby is absent or terminal;
 * otherwise it enables active state two. State two resets after its linked moby
 * becomes terminal. Three orb classes rotate in state one. Every non-early path
 * probes a radius-64 collision volume using a copied position whose w is 2.0, and
 * registers a draw callback only for a strictly positive returned index.
 */
void swingshotOrbUpdate_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    unsigned char state;
    float probePosition[4];

    if (D_2412A8 == 2)
        return;
    state = (unsigned char)moby->state;

    if (state == 0) {
        unsigned short oldMode = moby->modeBits;
        int linkedIndex = SOP32(pvars, 0x3C);
        Moby *linked = linkedIndex == -1
            ? 0
            : (Moby *)((unsigned char *)vaBEGIN_MOBY_PTR_Metropolis +
                       linkedIndex * 0x100);

        moby->modeBits = oldMode | 0x1000u;
        if (SOP32(pvars, 0x30) == -1 &&
            (linkedIndex == -1 || linked == 0 ||
             (unsigned char)linked->state == 0xFE ||
             (unsigned char)linked->state == 0xFD)) {
            int playerIndex;

            mobySetColorRgb_Metropolis(moby, 0xC0, 0xC0, 0xC0);
            for (playerIndex = 0; playerIndex < 4; ++playerIndex)
                cameraQueueHeightOffsetPulse_Metropolis(playerIndex);
            if (D_242B3C != 0) {
                float axis[4];

                moby->modeBits |= 0x0100u;
                mobyEffectMotionGetAxisVector_Metropolis(moby, axis, 1);
                matrixOrientToNegatedVector_Metropolis(moby->rMtx, axis, 0);
            }
            moby->state = 1;
        } else {
            moby->updateDist = (char)0xFF;
            moby->modeBits = oldMode | 0x1041u;
            moby->state = 2;
        }
    } else if (state == 1) {
        if (moby->oClass == 0x0323 || moby->oClass == 0x19C4 ||
            moby->oClass == 0x02F6) {
            moby->rotation[2] = angleAddWrapPi_Metropolis(
                moby->rotation[2], 0.052359883f);
        }
    } else if (state == 2 && SOP32(pvars, 0x3C) != -1) {
        Moby *linked =
            (Moby *)((unsigned char *)vaBEGIN_MOBY_PTR_Metropolis +
                     SOP32(pvars, 0x3C) * 0x100);

        if (linked == 0 || (unsigned char)linked->state == 0xFE ||
            (unsigned char)linked->state == 0xFD) {
            moby->modeBits =
                (unsigned short)((moby->modeBits | 0x1000u) & 0xFFBEu);
            mobyCallOClass09bbHelper18_Metropolis(
                moby, moby->position, moby->rotation, 0, 0);
            SOP32(pvars, 0x30) = -1;
            moby->state = 0;
        }
    }

    probePosition[0] = moby->position[0];
    probePosition[1] = moby->position[1];
    probePosition[2] = moby->position[2];
    probePosition[3] = 2.0f;
    if (playerProbeNearestActiveCollisionVolume_Metropolis(
            probePosition, 0, 64.0f) > 0) {
        vaRegisterDrawFunction_Metropolis(
            moby->oClass == 0x02F6
                ? swingshotOrbVariant02f6DrawCallback_Metropolis
                : swingshotOrbDrawCallback_Metropolis,
            moby);
    }
}

/* swingshotOrbVariant02f6DrawCallback_Metropolis  74 instructions
 * contract : animate and draw the single-sided class-02f6 orb ribbon
 * confidence: high
 * matchable: NO -- position is copied into the matrix with an EE qword transfer
 * risks    : the recovered draw routine trusts a complete 0x40-byte matrix
 *
 * The phase advances by 0.1 and wraps once at seven. A matrix is oriented from
 * row +0xd0 through two genuine atan2 calls, then its third basis row and the
 * copied source row are independently scaled by the shared class-02f6 scalar.
 * The call uses color 0x80084010, mode ten, and the Ghidra-dropped fifth integer
 * lane equal to one.
 */
void swingshotOrbVariant02f6DrawCallback_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;

    if (pvars != 0 && moby->drawn != 0) {
        float direction[4];
        float euler[4];
        float matrix[16];
        float phase = SOPF(pvars, 0x40) + 0.1f;

        SOPF(pvars, 0x40) = phase;
        if (phase >= 7.0f) {
            phase -= 7.0f;
            SOPF(pvars, 0x40) = phase;
        }

        direction[0] = moby->rMtx[4];
        direction[1] = moby->rMtx[5];
        direction[2] = moby->rMtx[6];
        direction[3] = moby->rMtx[7];
        euler[0] = 0.0f;
        euler[1] =
            -vaFastArcTan_Metropolis(
                vecLength3_Metropolis(direction), direction[2]) -
            1.5707964f;
        euler[2] = vaFastArcTan_Metropolis(direction[0], direction[1]);
        euler[3] = 1.0f;
        matrixFromEuler4x4_Metropolis(matrix, euler);

        vecScale_Metropolis(D_246B04, direction, direction);
        matrix[12] = moby->position[0];
        matrix[13] = moby->position[1];
        matrix[14] = moby->position[2];
        matrix[15] = moby->position[3];
        vecScale_Metropolis(D_246B04, &matrix[8], &matrix[8]);
        metropolisRecoveredDirectCall_00450b28(
            phase, matrix, D_246B00, 0x80084010u, 10, 1);
    }
}
