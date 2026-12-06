/* OClass 0x0cbe event arbitration and visual-effect helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"
#include <math.h>

extern unsigned char *g_matchTeamControlTable;              /* 0x34f4ec */
extern unsigned char *g_matchConfig;                        /* 0x2417c0 */
extern unsigned char *vaBEGIN_MOBY_PTR_Metropolis;          /* 0x2485dc */
extern int g_oClass0cbeTeamChoice_Metropolis;               /* 0x34f2f0 */
extern unsigned int g_oClass0cbeVisualArgB8_Metropolis;     /* 0x2470b8 */
extern unsigned int g_oClass0cbeVisualArgBC_Metropolis;     /* 0x2470bc */
extern unsigned int g_oClass0cbeVisualArgC0_Metropolis;     /* 0x2470c0 */
extern unsigned int g_oClass0cbeVisualArgC4_Metropolis;     /* 0x2470c4 */

extern void *guberEventCreateForMoby_Metropolis(
    Moby *moby, int eventType, int arg, int priority);
extern void guberEventWriteBytes_Metropolis(
    void *event, const void *source, int byteCount);
extern void guberEventReadBytes_Metropolis(
    void *event, void *destination, int byteCount);
extern int randomIntMod_Metropolis(int modulus);
extern int randomIntRangeInclusive_Metropolis(int low, int high);
extern float randomAngleRadians_Metropolis(void);
extern void teamControlActivatePathNode_Metropolis(
    int pathNodeIndex, int teamValue);
extern int mobyCountActiveInStateOrPVarGate_Metropolis(
    int bucket, int state, int usePVarGate);
extern int oClass0cbeHasQueuedArmEvent_Metropolis(Moby *moby);
extern void oClass0cbeQueueArmEvent_Metropolis(Moby *moby);
extern int oClass0cbeHasQueuedTeamChoiceEvent_Metropolis(Moby *moby);
extern int oClass0cbeHasQueuedPathActivateEvent_Metropolis(Moby *moby);
extern void oClass0cbeQueuePathActivateEvent_Metropolis(Moby *moby);
extern void oClass0cbeDrawVisualEffectTex_Metropolis(
    float scale, float angle, float alpha,
    const float *position, unsigned int visualArgA, int randomLane,
    unsigned int visualArgB, int mode, Moby *moby);

/* oClass0cbeQueueTeamChoiceEvent_Metropolis  34 instructions
 * contract : queue type one with priority 0x9c4 and write a team-choice word
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : pvar, control table, and allocated event are trusted
 *
 * ## TABLE VALUE ZERO MAPS TO ONE; ONE MAPS TO ZERO
 *
 * Every other table value chooses randomly modulo two. Retail ignores the
 * event-writer's live return value; this callback's useful result is its event.
 */
void oClass0cbeQueueTeamChoiceEvent_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    void *event = guberEventCreateForMoby_Metropolis(moby, 1, 0, 0x9C4);
    int controlSlot = *(int *)(pvars + 0x1C);
    int teamValue = *(int *)(g_matchTeamControlTable +
                            controlSlot * 4 + 0x88);
    int choice;

    if (teamValue == 0)
        choice = 1;
    else if (teamValue == 1)
        choice = 0;
    else
        choice = randomIntMod_Metropolis(2);
    guberEventWriteBytes_Metropolis(event, &choice, 4);
}

/* oClass0cbeHandleGuberEvent_Metropolis  57 instructions
 * contract : apply arm, ordered team-choice, or path-activation event types
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : event and pvar pointers are trusted; timestamp addition wraps
 *
 * ## TYPE ONE ACCEPTS A STRICTLY EARLIER COMPOSITE EVENT TICK
 *
 * The accepted key is `event.word1 + (event.word0 >> 13)`. A stored -1 gate
 * accepts unconditionally; otherwise only a signed key smaller than the gate
 * replaces both global choice and pvar +0x68.
 */
void oClass0cbeHandleGuberEvent_Metropolis(
    Moby *moby, void *eventPointer)
{
    unsigned char *event = (unsigned char *)eventPointer;
    unsigned char *pvars = (unsigned char *)moby->pVar;
    unsigned int header = *(unsigned int *)(event + 0x00);
    unsigned int eventType = header & 0x0Fu;

    if (eventType == 0u) {
        *(int *)(pvars + 0x40) = 1;
    } else if (eventType == 1u) {
        int choice;
        int currentGate = *(int *)(pvars + 0x68);

        guberEventReadBytes_Metropolis(event, &choice, 4);
        if (currentGate == -1) {
            int eventKey = (int)(*(unsigned int *)(event + 4) +
                                 (header >> 13));

            g_oClass0cbeTeamChoice_Metropolis = choice;
            *(int *)(pvars + 0x68) = eventKey;
        } else {
            int eventKey = (int)(*(unsigned int *)(event + 4) +
                                 (header >> 13));

            if (eventKey < currentGate) {
                g_oClass0cbeTeamChoice_Metropolis = choice;
                *(int *)(pvars + 0x68) = eventKey;
            }
        }
    } else if (eventType == 2u) {
        int controlSlot = *(int *)(pvars + 0x1C);
        int teamValue = *(int *)(g_matchTeamControlTable +
                                controlSlot * 4 + 0x88);

        teamControlActivatePathNode_Metropolis(
            *(int *)(pvars + 0xAC), teamValue);
        *(int *)(pvars + 0xBC) = 0;
        ++*(int *)(pvars + 0xB8);
    }
}

/* oClass0cbeMaybeQueueStateEvents_Metropolis  83 instructions
 * contract : in non-master state two, queue the next arm/team/path event whose
 *            world and timer gates are satisfied; always return zero
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : linked index and global pointers are trusted; threshold conversion
 *            follows the live EE FCSR rounding mode
 *
 * ## PATH DELAY IS (ACTIVATION_COUNT * 10 + 30) * 60
 *
 * Before activation, an empty state-five bucket queues the arm event. After
 * activation, a qualifying linked 0x1c57 state-two moby can queue team choice,
 * then an empty state-seven bucket and an elapsed delay can queue path activation.
 */
int oClass0cbeMaybeQueueStateEvents_Metropolis(
    Moby *moby, int masterMode)
{
    unsigned char *pvars;

    if (masterMode != 0 || (unsigned char)moby->state != 2u)
        return 0;

    pvars = (unsigned char *)moby->pVar;
    if (*(int *)(pvars + 0x40) == 0) {
        if (mobyCountActiveInStateOrPVarGate_Metropolis(
                *(int *)(pvars + 0xB0), 5, 0) == 0 &&
            !oClass0cbeHasQueuedArmEvent_Metropolis(moby)) {
            oClass0cbeQueueArmEvent_Metropolis(moby);
        }
        return 0;
    }

    if (*(int *)(g_matchConfig + 0x180) == 0) {
        int linkedIndex = *(int *)(pvars + 0xB4);

        if (linkedIndex >= 0) {
            unsigned char *linked =
                vaBEGIN_MOBY_PTR_Metropolis + linkedIndex * 0x100;

            if (*(short *)(linked + 0xAA) == 0x1C57 &&
                linked[0x20] == 2u &&
                !oClass0cbeHasQueuedTeamChoiceEvent_Metropolis(moby)) {
                oClass0cbeQueueTeamChoiceEvent_Metropolis(moby);
            }
        }
    }

    if (mobyCountActiveInStateOrPVarGate_Metropolis(
            *(int *)(pvars + 0xAC), 7, 0) == 0) {
        int activationCount = *(int *)(pvars + 0xB8);
        int threshold = (int)lrintf(
            (float)(activationCount * 10 + 30) * 60.0f);

        if (*(int *)(pvars + 0xBC) >= threshold &&
            !oClass0cbeHasQueuedPathActivateEvent_Metropolis(moby)) {
            oClass0cbeQueuePathActivateEvent_Metropolis(moby);
        }
    }
    return 0;
}

/* oClass0cbeVisualDrawCallback_Metropolis  53 instructions
 * contract : emit one full-scale and one half-scale randomized visual layer
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : four visual globals and moby are trusted; draw helper uses nine
 *            mixed float/integer ABI lanes including hidden t0/t1 arguments
 *
 * ## RANDOM ORDER IS INTENSITY, ANGLE, INTENSITY, ANGLE
 */
void oClass0cbeVisualDrawCallback_Metropolis(Moby *moby)
{
    int firstRandom = randomIntRangeInclusive_Metropolis(0x5F, 0x6F);
    float firstAngle = randomAngleRadians_Metropolis();

    oClass0cbeDrawVisualEffectTex_Metropolis(
        *(float *)((unsigned char *)moby + 0x2C), firstAngle, 1.0f,
        moby->position, g_oClass0cbeVisualArgC0_Metropolis, firstRandom,
        g_oClass0cbeVisualArgB8_Metropolis, 2, moby);

    {
        float halfScale = *(float *)((unsigned char *)moby + 0x2C) * 0.5f;
        int secondRandom = randomIntRangeInclusive_Metropolis(0x6F, 0x7F);
        float secondAngle = randomAngleRadians_Metropolis();

        oClass0cbeDrawVisualEffectTex_Metropolis(
            halfScale, secondAngle, 1.0f,
            moby->position, g_oClass0cbeVisualArgC4_Metropolis, secondRandom,
            g_oClass0cbeVisualArgBC_Metropolis, 2, moby);
    }
}

/* oClass0cbeInitVisualEffectTexState_Metropolis  34 instructions
 * contract : initialize the 0x88-byte effect-texture state's four rows,
 *            auxiliary scalars, zero pair, and packed descriptor
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : destination must hold at least 0x88 bytes and permit 64-bit stores
 *
 * ## PACKED +0X80 DESCRIPTOR IS 0X0000FF9000000260
 */
void oClass0cbeInitVisualEffectTexState_Metropolis(void *statePointer)
{
    unsigned char *state = (unsigned char *)statePointer;

    *(float *)(state + 0x3C) = 1.0f;
    *(unsigned long long *)(state + 0x80) = 0x0000FF9000000260ULL;
    *(float *)(state + 0x14) = -1.0f;
    *(unsigned long long *)(state + 0x70) = 0;
    *(int *)(state + 0x50) = 0;
    *(int *)(state + 0x54) = 0;
    *(float *)(state + 0x58) = 1.0f;
    *(int *)(state + 0x5C) = 0;
    *(int *)(state + 0x60) = 0;
    *(float *)(state + 0x64) = 1.0f;
    *(float *)(state + 0x68) = 1.0f;
    *(float *)(state + 0x6C) = 1.0f;

    *(float *)(state + 0x08) = -1.0f;
    *(float *)(state + 0x18) = 1.0f;
    *(float *)(state + 0x28) = -1.0f;
    *(float *)(state + 0x38) = 1.0f;
    *(float *)(state + 0x04) = -1.0f;
    *(float *)(state + 0x24) = 1.0f;
    *(float *)(state + 0x34) = 1.0f;
    *(int *)(state + 0x00) = 0;
    *(int *)(state + 0x10) = 0;
    *(int *)(state + 0x20) = 0;
    *(int *)(state + 0x30) = 0;
    *(float *)(state + 0x0C) = 1.0f;
    *(float *)(state + 0x1C) = 1.0f;
    *(float *)(state + 0x2C) = 1.0f;
}
