/* Node / anti-vehicle turret paired-moby lifecycle and update state machine.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

extern unsigned char *g_mobyPoolBase;                  /* 0x2485dc */
extern unsigned short *g_mobyGroupEntryLists[];        /* 0x28eaa0 */
extern int g_mobyGroupIndexLimit;                      /* 0x248618 */
extern unsigned char *g_matchTeamControlTable;         /* 0x34f4ec */
extern unsigned char *g_matchRules;                    /* 0x2417c0 */
extern int g_gameTick_Metropolis;                      /* 0x2412ac */
extern float g_nodeTurretYawOffsetDegrees_Metropolis;  /* 0x2477f4 */
extern unsigned char g_nodeTurretColorPalette[];       /* 0x246448 */

extern int nodeOrTurretGetLinkedTeamValue_Metropolis(const void *pvars);
extern void *vaGuberGetObjectByMoby_Metropolis(Moby *moby);
extern void vaMobyDeleteFunc_Metropolis(Moby *moby);
extern void *guberMobyEnsureStatic_Metropolis(
    Moby *moby, int uid, int enabled);
extern void mobyRegisterTrackedMoby_Metropolis(Moby *moby, int slot);
extern float angleAddWrapPi_Metropolis(float lhs, float rhs);
extern void matrixFromEuler3x3_Metropolis(
    float *matrix, const float *rotation);
extern Moby *vaMobyCreateFunc_Metropolis(int oClass, int pvarSize);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(Moby *moby);
extern void soundStopHandlesForOwner_Metropolis(Moby *moby, int includeLoops);
extern void mobySetStateAndRememberPrevious_Metropolis(
    Moby *moby, int state, int previousState);
extern void mobyAnimSetSequenceImmediate_Metropolis(
    Moby *moby, int sequence, int mode);
extern void memFill32_Metropolis(
    void *destination, unsigned int value, int bytes);
extern int mobyConsumeStateEntryLatch_Metropolis(Moby *moby);
extern void mobyAnimBlendToSequence_Metropolis(
    Moby *moby, int sequence, int startFrame, int blendFrames);
extern int mobyIsOClass0cbe_Metropolis(Moby *moby);
extern int mobyIsOClass1a47_Metropolis(Moby *moby);
extern void family2ActorTargetAddControlPathEntry_Metropolis(
    int path, unsigned int group);
extern void family2ActorTargetAddTeamPathEntry_Metropolis(
    int path, unsigned int group);
extern void nodeOrTurretUpdateTargetJointVector_Metropolis(
    Moby *moby, void *pvars);
extern void turretUpdateManipulatorTweens_Metropolis(
    Moby *moby, void *pvars);
extern void nodeOrTurretMaybeEnterFiringState_Metropolis(Moby *moby);
extern int playerStateEventBitIsSet_Metropolis(void *object, int bit);
extern void playerQueueStateEventNotification_Metropolis(
    void *object, int eventId);
extern int vaCollMobysSphereFix_Metropolis(
    float radius, const float *position, int enabled, int zeroA, int zeroB);
extern void teamControlResetNodeMobyState_Metropolis(Moby *moby);
extern float randomFloatRange_Metropolis(float minimum, float maximum);

#define NUT_U8(base, offset) \
    (*(unsigned char *)((unsigned char *)(base) + (offset)))
#define NUT_S16(base, offset) \
    (*(short *)((unsigned char *)(base) + (offset)))
#define NUT_U16(base, offset) \
    (*(unsigned short *)((unsigned char *)(base) + (offset)))
#define NUT_I32(base, offset) \
    (*(int *)((unsigned char *)(base) + (offset)))
#define NUT_U32(base, offset) \
    (*(unsigned int *)((unsigned char *)(base) + (offset)))
#define NUT_F32(base, offset) \
    (*(float *)((unsigned char *)(base) + (offset)))
#define NUT_PTR(base, offset) \
    (*(void **)((unsigned char *)(base) + (offset)))

static unsigned char *nodeTurretClass(Moby *moby)
{
    return (unsigned char *)NUT_PTR(moby, 0x24);
}

static void nodeTurretDisableCollision(Moby *moby)
{
    NUT_PTR(moby, 0x98) = 0;
    moby->modeBits = (moby->modeBits | 0x41u) & 0xEFFFu;
    soundStopHandlesForOwner_Metropolis(moby, 1);
}

static void nodeTurretEnableClassCollision(Moby *moby)
{
    unsigned char *mobyClass = nodeTurretClass(moby);
    unsigned int bits = moby->modeBits & 0xFFBEu;

    bits |= NUT_U16(mobyClass, 0x44) & 0x1000u;
    moby->modeBits = (unsigned short)bits;
    NUT_PTR(moby, 0x98) = NUT_PTR(mobyClass, 0x10);
}

static int nodeTurretGroupContainsMoby(Moby *owner, Moby *wanted)
{
    unsigned char *pvars = (unsigned char *)owner->pVar;
    unsigned int group = NUT_U32(pvars, 0xAC);
    unsigned short *cursor = g_mobyGroupEntryLists[group];

    while ((group & 0xFFu) != 0xFFu &&
           (int)group <= g_mobyGroupIndexLimit && cursor != 0) {
        Moby *candidate;

        if (NUT_S16(cursor, -2) < 0 &&
            cursor != g_mobyGroupEntryLists[group])
            break;
        candidate = (Moby *)(g_mobyPoolBase +
            (*cursor & 0x7FFFu) * 0x100);
        ++cursor;
        if (candidate == 0)
            break;
        if (candidate == wanted)
            return 1;
    }
    return 0;
}

static void nodeTurretNotifyTarget(Moby *moby, unsigned char *pvars)
{
    Moby *target = (Moby *)NUT_PTR(pvars, 0x220);
    void *object;

    if (moby->oClass == 0x1A63) {
        int notify = 1;
        int team;

        object = vaGuberGetObjectByMoby_Metropolis(target);
        if (object == 0 || (NUT_U8(object, 3) & 0x0Fu) != 0)
            return;
        if (playerStateEventBitIsSet_Metropolis(object, 0x1D) != 0)
            return;
        if (g_matchRules != 0 && NUT_U8(g_matchRules, 0x18F) == 0)
            return;

        team = NUT_I32(pvars, 0x22C);
        if (team >= 0 && team < 2) {
            int ownerIndex = NUT_I32(
                g_matchTeamControlTable, 0x40 + team * 4);
            Moby *owner = (Moby *)(g_mobyPoolBase + ownerIndex * 0x100);

            if (nodeTurretGroupContainsMoby(owner, moby))
                notify = 0;
        }
        if (notify)
            playerQueueStateEventNotification_Metropolis(object, 0x1D);
    } else if (moby->oClass == 0x1BBD) {
        object = vaGuberGetObjectByMoby_Metropolis(target);
        if (object != 0 && (NUT_U8(object, 3) & 0x0Fu) == 3) {
            void *player = NUT_PTR(object, 0x2D8);

            if (player == 0)
                player = NUT_PTR(object, 0x2DC);
            if (player != 0 &&
                playerStateEventBitIsSet_Metropolis(player, 0x20) == 0) {
                playerQueueStateEventNotification_Metropolis(player, 0x20);
            }
        }
    }
}

static void nodeTurretUpdateLinkedColor(Moby *moby, unsigned char *pvars)
{
    int linkedIndex = NUT_I32(pvars, 0x24C);
    Moby *paired = (Moby *)NUT_PTR(pvars, 0x258);

    if (linkedIndex < 0)
        return;
    {
        Moby *linked = (Moby *)(g_mobyPoolBase + linkedIndex * 0x100);

        if (mobyIsOClass0cbe_Metropolis(linked)) {
            int controlIndex = NUT_I32(linked->pVar, 0x1C);
            int palette = NUT_I32(
                g_matchTeamControlTable, 0x88 + controlIndex * 4);

            if (palette < 0) {
                NUT_U32(moby, 0x78) = 0x80FFFFFFu;
            } else {
                unsigned char *rgb = g_nodeTurretColorPalette + palette * 3;

                NUT_U32(moby, 0x78) = 0x80000000u |
                    (unsigned int)rgb[0] |
                    ((unsigned int)rgb[1] << 8) |
                    ((unsigned int)rgb[2] << 16);
            }
        } else if (mobyIsOClass1a47_Metropolis(linked)) {
            NUT_U32(moby, 0x78) = NUT_U32(linked, 0x78);
        }
    }
    if (paired != 0)
        NUT_U32(paired, 0x78) = NUT_U32(moby, 0x78);
}

/* nodeOrAntiVehicleTurretUpdate_Metropolis  776 instructions
 * contract : initialize the paired turret and run its target, collision,
 *            animation, firing, notification, destruction, and color states
 * confidence: high
 * matchable: NO -- retail qword-copies paired position and rotation
 * risks    : configuration, linked indexes, paired allocation, groups, team
 *            tables, target objects, and class collision data are trusted
 *
 * Main and paired mobies trade collision ownership in states 1/2/3. State 4
 * aims/fires and publishes class-specific objective events, state 5 recoils,
 * states 6/7 disable both, and state 9 waits for a clear 0.75-radius restore.
 */
void nodeOrAntiVehicleTurretUpdate_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    int linkedTeam;
    unsigned int stateTimer = NUT_U16(moby, 0x96);

    if (stateTimer != 0xFFFFu)
        NUT_U16(moby, 0x96) = (unsigned short)(stateTimer + 1u);
    linkedTeam = nodeOrTurretGetLinkedTeamValue_Metropolis(pvars);

    if ((unsigned char)moby->state != 0 &&
        linkedTeam != NUT_I32(pvars, 0x22C)) {
        void *guber = vaGuberGetObjectByMoby_Metropolis(moby);
        unsigned char triggers = NUT_U8(moby, 0xBE);

        NUT_I32(pvars, 0x22C) = linkedTeam;
        NUT_I32(guber, 0x28) = linkedTeam;
        if (linkedTeam == 0)
            triggers = (triggers | 0x10u) & 0xF7u;
        else if (linkedTeam == 1)
            triggers = (triggers | 0x08u) & 0xEFu;
        else
            triggers &= 0xE7u;
        NUT_U8(moby, 0xBE) = triggers;
    }

    switch ((unsigned char)moby->state) {
    case 0: {
        void *guber;
        float maximumRadius;
        int requiredDistance;
        Moby *paired;
        int pairedOClass = 0;
        unsigned char *mainClass;
        unsigned char *pairedClass;

        if (NUT_U8(g_matchRules, 0x193) == 0) {
            vaMobyDeleteFunc_Metropolis(moby);
            return;
        }
        guber = guberMobyEnsureStatic_Metropolis(moby, -1, 1);
        NUT_I32(pvars, 0x22C) = -2;
        NUT_I32(guber, 0x28) = linkedTeam;
        mobyRegisterTrackedMoby_Metropolis(moby, -1);
        NUT_I32(pvars, 0x200) = -1;
        NUT_I32(pvars, 0x204) = 0;
        NUT_I32(pvars, 0x208) = 0;
        NUT_I32(pvars, 0x224) = 0;
        NUT_I32(pvars, 0x218) = 0;
        if (NUT_I32(pvars, 0x234) == 0)
            NUT_I32(pvars, 0x234) = 3;
        if (NUT_I32(pvars, 0x238) == 0)
            NUT_I32(pvars, 0x238) = 30;
        if (NUT_F32(pvars, 0x23C) == 0.0f)
            NUT_F32(pvars, 0x23C) = 75.0f;
        if (NUT_F32(pvars, 0x250) == 0.0f)
            NUT_F32(pvars, 0x250) = 16.0f;
        if (NUT_F32(pvars, 0x25C) == 0.0f)
            NUT_F32(pvars, 0x25C) =
                NUT_I32(pvars, 0x230) == 0 ? 16.0f : 128.0f;

        maximumRadius = NUT_F32(pvars, 0x250);
        if (maximumRadius < NUT_F32(pvars, 0x25C))
            maximumRadius = NUT_F32(pvars, 0x25C);
        requiredDistance = (int)maximumRadius + 15;
        if ((unsigned char)moby->updateDist < requiredDistance) {
            if (requiredDistance > 255)
                requiredDistance = 255;
            moby->updateDist = (char)requiredDistance;
        }
        if (moby->drawDist < (unsigned char)moby->updateDist)
            moby->drawDist = (unsigned char)moby->updateDist;

        moby->rotation[2] = angleAddWrapPi_Metropolis(
            moby->rotation[2],
            g_nodeTurretYawOffsetDegrees_Metropolis * 0.017453292f);
        matrixFromEuler3x3_Metropolis(moby->rMtx, moby->rotation);
        NUT_I32(pvars, 0x21C) = -1;
        NUT_F32(pvars, 0x254) =
            NUT_F32(pvars, 0x250) * 0.75f *
            (NUT_F32(pvars, 0x250) * 0.75f);
        NUT_F32(pvars, 0x20C) =
            NUT_F32(pvars, 0x25C) * 0.75f *
            (NUT_F32(pvars, 0x25C) * 0.75f);

        if (moby->oClass == 0x1A63 || moby->oClass == 0x1BBD)
            pairedOClass = 0x15CA;
        else if (moby->oClass == 0x16FE)
            pairedOClass = 0x1B17;
        if (pairedOClass != 0)
            NUT_PTR(pvars, 0x258) =
                vaMobyCreateFunc_Metropolis(pairedOClass, 0);
        if (moby->oClass == 0x1BBD)
            NUT_F32(pvars, 0x40) = 1.5f;

        paired = (Moby *)NUT_PTR(pvars, 0x258);
        __builtin_memcpy(paired->position, moby->position, 16);
        __builtin_memcpy(paired->rotation, moby->rotation, 16);
        mainClass = nodeTurretClass(moby);
        pairedClass = nodeTurretClass(paired);
        paired->scale = NUT_F32(pairedClass, 0x24) *
            (moby->scale / NUT_F32(mainClass, 0x24));
        paired->drawDist = moby->drawDist;
        paired->drawn = 1;
        paired->pParent = moby;
        __builtin_memcpy((unsigned char *)paired + 0x38,
                         (unsigned char *)moby + 0x38, 8);
        mobyRefreshTransformBoundsAndGrid_Metropolis(paired);

        nodeTurretDisableCollision(moby);
        moby->modeBits |= 0x4000u;
        NUT_U8(pvars, 0x3E) = 3;
        NUT_F32(pvars, 0x30) = (float)NUT_S16(pvars, 0x34);
        if (NUT_I32(pvars, 0x230) == 0) {
            mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
        } else {
            mobyAnimSetSequenceImmediate_Metropolis(moby, 2, 0);
            NUT_F32(moby, 0x48) = 1.0f;
            mobySetStateAndRememberPrevious_Metropolis(moby, 3, -1);
        }
        memFill32_Metropolis(pvars + 0x80, 0, 0x80);
        memFill32_Metropolis(pvars + 0x100, 0, 0x80);
        memFill32_Metropolis(pvars + 0x180, 0, 0x80);
        NUT_F32(pvars, 0xF0) = 1.0f;
        NUT_F32(pvars, 0x170) = 1.0f;
        NUT_F32(pvars, 0x1F0) = 1.0f;
        break;
    }
    case 1: {
        Moby *paired = (Moby *)NUT_PTR(pvars, 0x258);

        if (NUT_I32(pvars, 0x230) != 0) {
            mobySetStateAndRememberPrevious_Metropolis(moby, 3, -1);
            break;
        }
        NUT_U8(pvars, 0x38) = (unsigned char)linkedTeam;
        if (mobyConsumeStateEntryLatch_Metropolis(moby)) {
            Moby *linked;

            if (NUT_U8(moby, 0x43) != 1)
                mobyAnimBlendToSequence_Metropolis(moby, 1, 0, 10);
            NUT_F32(moby, 0x48) = -1.0f;
            linked = (Moby *)(g_mobyPoolBase +
                NUT_I32(pvars, 0x24C) * 0x100);
            if (mobyIsOClass0cbe_Metropolis(linked)) {
                family2ActorTargetAddControlPathEntry_Metropolis(
                    NUT_I32(linked->pVar, 0x1C), moby->group);
            } else if (mobyIsOClass1a47_Metropolis(linked)) {
                family2ActorTargetAddTeamPathEntry_Metropolis(
                    NUT_I32(linked->pVar, 0x2C), moby->group);
            }
        }
        if ((NUT_U8(moby, 0x60) & 2u) != 0) {
            mobyAnimSetSequenceImmediate_Metropolis(moby, 0, 0);
            nodeTurretDisableCollision(moby);
            nodeTurretEnableClassCollision(paired);
        }
        break;
    }
    case 2: {
        Moby *paired = (Moby *)NUT_PTR(pvars, 0x258);

        if (mobyConsumeStateEntryLatch_Metropolis(moby)) {
            nodeOrTurretUpdateTargetJointVector_Metropolis(moby, pvars);
            nodeTurretDisableCollision(paired);
            nodeTurretEnableClassCollision(moby);
            if (NUT_U8(moby, 0x43) != 1)
                mobyAnimBlendToSequence_Metropolis(moby, 1, 0, 10);
            NUT_F32(moby, 0x48) = 1.0f;
        }
        if ((NUT_U8(moby, 0x60) & 2u) != 0) {
            if (NUT_U8(moby, 0x43) != 2)
                mobyAnimBlendToSequence_Metropolis(moby, 2, 0, 10);
            NUT_F32(moby, 0x48) = 1.0f;
            mobySetStateAndRememberPrevious_Metropolis(moby, 4, -1);
        }
        turretUpdateManipulatorTweens_Metropolis(moby, pvars);
        break;
    }
    case 3: {
        Moby *paired = (Moby *)NUT_PTR(pvars, 0x258);

        if (mobyConsumeStateEntryLatch_Metropolis(moby)) {
            nodeTurretDisableCollision(paired);
            nodeTurretEnableClassCollision(moby);
            if (NUT_U8(moby, 0x43) != 2)
                mobyAnimBlendToSequence_Metropolis(moby, 2, 0, 10);
            NUT_F32(moby, 0x48) = 1.0f;
        }
        break;
    }
    case 4:
        nodeOrTurretUpdateTargetJointVector_Metropolis(moby, pvars);
        if ((NUT_U8(moby, 0x60) & 2u) != 0 || NUT_U16(moby, 0x96) > 10)
            nodeOrTurretMaybeEnterFiringState_Metropolis(moby);
        turretUpdateManipulatorTweens_Metropolis(moby, pvars);
        nodeTurretNotifyTarget(moby, pvars);
        break;
    case 5:
        nodeOrTurretUpdateTargetJointVector_Metropolis(moby, pvars);
        turretUpdateManipulatorTweens_Metropolis(moby, pvars);
        if (mobyConsumeStateEntryLatch_Metropolis(moby)) {
            if (NUT_U8(moby, 0x43) != 3)
                mobyAnimBlendToSequence_Metropolis(moby, 3, 0, 5);
            NUT_F32(moby, 0x48) = 1.0f;
        }
        if ((NUT_U8(moby, 0x60) & 2u) != 0) {
            if (NUT_U8(moby, 0x43) != 2)
                mobyAnimBlendToSequence_Metropolis(moby, 2, 0, 5);
            NUT_F32(moby, 0x48) = 1.0f;
            moby->state = 4;
            NUT_F32(pvars, 0x218) =
                randomFloatRange_Metropolis(-0.15f, 0.05f);
        }
        break;
    case 6:
    case 7: {
        Moby *paired = (Moby *)NUT_PTR(pvars, 0x258);

        if ((moby->modeBits & 1u) != 0 &&
            (paired->modeBits & 1u) != 0)
            break;
        nodeTurretDisableCollision(moby);
        nodeTurretDisableCollision(paired);
        break;
    }
    case 9: {
        Moby *paired;

        if ((g_gameTick_Metropolis & 0x1F) != 0)
            break;
        nodeTurretDisableCollision(moby);
        paired = (Moby *)NUT_PTR(pvars, 0x258);
        if (paired != 0)
            nodeTurretDisableCollision(paired);
        if (vaCollMobysSphereFix_Metropolis(
                0.75f, moby->position, 1, 0, 0) != 0)
            break;
        teamControlResetNodeMobyState_Metropolis(moby);
        if (NUT_I32(pvars, 0x230) == 0) {
            if (NUT_U8(moby, 0x43) != 0)
                mobyAnimBlendToSequence_Metropolis(moby, 0, 0, 1);
            NUT_F32(moby, 0x48) = 1.0f;
            mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
        } else {
            mobySetStateAndRememberPrevious_Metropolis(moby, 3, -1);
        }
        break;
    }
    default:
        break;
    }

    nodeTurretUpdateLinkedColor(moby, pvars);
}
