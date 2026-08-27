/* Node / anti-vehicle-turret guber-event handler.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

typedef struct NodeTurretGuberEvent {
    unsigned int header;
    int orderOrTick;
} GuberEvent;

typedef struct NodeTurretVehicleChild {
    unsigned char pad00[0x2D0];
    Moby *owner;
} VehicleChild;

extern unsigned char *g_mobyPoolBase;
extern unsigned short *g_mobyGroupEntryLists[]; /* 0x28eaa0 */
extern int g_mobyGroupIndexLimit;               /* 0x248618 */
extern unsigned char *g_matchTeamControlTable;  /* 0x34f4ec */
extern unsigned char *g_matchRules;             /* 0x2417c0 */
extern int *g_playerCount;                       /* 0x2412a0 */
extern float D_242AB0[4];

extern int playerProbeNearestActiveCollisionVolume_Metropolis(
    const float *point, float *outDistanceSquared, float radius);
extern void sharedEffectBurstCreate_Metropolis(
    float f0, float f1, float f2, float f3, const float *position,
    int i01, int i02, int i03, int i04, int i05,
    int i06, int i07, int i08, int i09, int i10,
    int i11, int i12, int i13, int i14, int i15,
    int i16, int i17, int i18, int i19, int i20,
    int i21, int i22, int i23, int i24, int i25);
extern void effectEmitImpactBurst_Metropolis(
    float loA, float hiA, float loB, float hiB,
    float loC, float hiC, float loD, float hiD,
    Moby *moby, int count, const void *anchor, int alpha,
    int life, int i9, int i10, int i11, int stack0, int stack1);
extern int vaSoundMobyPlayFunc_Metropolis(int sound, int flags, Moby *moby);
extern int soundMarkHandleFlag40_Metropolis(int handle, const void *payload);
extern void mobySetStateAndRememberPrevious_Metropolis(
    Moby *moby, int state, int previousState);
extern void *vaGetMissionDef_Metropolis(int index);
extern void playerQueueStateEventNotification_Metropolis(void *player, int eventId);
extern void mobyAnimSetSequenceImmediate_Metropolis(Moby *moby, int sequence, int mode);
extern void guberEventReadBytes_Metropolis(GuberEvent *event, void *out, int size);
extern void teamControlActivatePathNode_Metropolis(int node, int value);
extern VehicleChild *vehicleChildFindByHandle_Metropolis(unsigned int handle);
extern void *vaGuberGetObjectByUID_Metropolis(int uid);

#define NGE_U8(base, offset) \
    (*(unsigned char *)((unsigned char *)(base) + (offset)))
#define NGE_I16(base, offset) \
    (*(short *)((unsigned char *)(base) + (offset)))
#define NGE_I32(base, offset) \
    (*(int *)((unsigned char *)(base) + (offset)))
#define NGE_U32(base, offset) \
    (*(unsigned int *)((unsigned char *)(base) + (offset)))
#define NGE_F32(base, offset) \
    (*(float *)((unsigned char *)(base) + (offset)))
#define NGE_PTR(base, offset) \
    (*(unsigned char **)((unsigned char *)(base) + (offset)))

static Moby *nodeEventMobyFromGroupEntry(unsigned short entry)
{
    return (Moby *)(g_mobyPoolBase + (entry & 0x7FFFu) * 0x100);
}

static int nodeEventGroupContainsMoby(unsigned char *owner, Moby *wanted)
{
    unsigned int group = NGE_U32(owner, 0xAC);
    unsigned short *cursor = g_mobyGroupEntryLists[group];

    while ((group & 0xFFu) != 0xFFu &&
           (int)group <= g_mobyGroupIndexLimit && cursor != 0) {
        Moby *candidate;
        if (NGE_I16(cursor, -2) < 0 &&
            cursor != g_mobyGroupEntryLists[group])
            break;
        candidate = nodeEventMobyFromGroupEntry(*cursor++);
        if (candidate == 0)
            break;
        if (candidate == wanted)
            return 1;
    }
    return 0;
}

static void nodeEventEmitDestroyedEffects(Moby *moby, unsigned char *pvars)
{
    unsigned int probe[4] = {
        ((unsigned int *)moby->position)[0],
        ((unsigned int *)moby->position)[1],
        ((unsigned int *)moby->position)[2],
        0x40600000u
    };

    if (playerProbeNearestActiveCollisionVolume_Metropolis(
            (const float *)probe, 0,
            (float)(unsigned char)moby->updateDist) != -1) {
        unsigned int payload[4] = {0, 0, 0, 0};
        int handle;
        sharedEffectBurstCreate_Metropolis(
            0.75f, 0.0f, 0.0f, 2.0f, moby->position,
            0, 5, 5, 5, 5, 5, 0,
            0, 1, 1, 0, 1, 1, 0x01010000, 0,
            0x00388ef7, 0x000063f7, 0x00407fff, 0x000020ff,
            0x00008fff, 0x003064ff, 0x7f60a0ff, 0x280000ff,
            0x003064ff, 0);
        effectEmitImpactBurst_Metropolis(
            3.0f, 6.0f, 3.0f, 6.0f,
            -1.0f, -1.0f, 1.0f, 1.0f,
            moby, 31, D_242AB0, 0xFF,
            180, 0, 0, 35, 0, 3);
        handle = vaSoundMobyPlayFunc_Metropolis(
            NGE_I32(pvars, 0x230) != 0 ? 1 : 5, 0, moby);
        payload[2] = 0x3F800000u;
        soundMarkHandleFlag40_Metropolis(handle, payload);
    }
}

/* nodeOrTurretHandleGuberEvent_Metropolis  383 instructions
 * contract : apply ordered target events, path activation, and the destroyed
 *            transition including final-group/team notification behavior
 * confidence: high
 * matchable: NO -- destruction builds qword temporaries and an MMI sound payload
 * risks    : group lists, team objective indices, vtable slots, vehicle handles,
 *            and player/team pointers are trusted exactly as in retail
 */
void nodeOrTurretHandleGuberEvent_Metropolis(Moby *moby, GuberEvent *event)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    unsigned int header = event->header;
    unsigned int type = header & 0xFu;

    if (type == 1) {
        if (moby->state != 7) {
            unsigned int group = (unsigned char)moby->group;
            unsigned short *cursor = g_mobyGroupEntryLists[group];
            int destroyedCount = 0;

            nodeEventEmitDestroyedEffects(moby, pvars);
            mobySetStateAndRememberPrevious_Metropolis(moby, 7, -1);
            while (group != 0xFFu &&
                   (int)group <= g_mobyGroupIndexLimit && cursor != 0) {
                Moby *candidate;
                if (NGE_I16(cursor, -2) < 0 &&
                    cursor != g_mobyGroupEntryLists[group])
                    break;
                candidate = nodeEventMobyFromGroupEntry(*cursor++);
                if (candidate == 0)
                    break;
                if (candidate->state == 7)
                    ++destroyedCount;
            }
            if (destroyedCount == 1) {
                int suppress = g_matchRules != 0 &&
                               NGE_U8(g_matchRules, 0x18F) == 0;
                if (!suppress) {
                    int team = NGE_I32(pvars, 0x22C);
                    int belongsToObjective = 0;
                    if (team >= 0 && team < 2) {
                        int ownerIndex = NGE_I32(
                            g_matchTeamControlTable, 0x40 + team * 4);
                        Moby *ownerMoby = (Moby *)(
                            g_mobyPoolBase + ownerIndex * 0x100);
                        belongsToObjective = nodeEventGroupContainsMoby(
                            (unsigned char *)ownerMoby->pVar, moby);
                    }
                    if (!belongsToObjective) {
                        int i;
                        for (i = 0; i < *g_playerCount; ++i) {
                            unsigned char *player =
                                (unsigned char *)vaGetMissionDef_Metropolis(i);
                            if (NGE_I32(player, 0x2548) == team)
                                playerQueueStateEventNotification_Metropolis(
                                    player, 0x25);
                        }
                    }
                }
            }
        }
        NGE_I32(pvars, 0x204) = 1;
        NGE_I32(pvars, 0x200) = -1;
        NGE_I32(pvars, 0x208) = event->orderOrTick;
        NGE_I32(pvars, 0x30) = 0;
        mobyAnimSetSequenceImmediate_Metropolis(moby, 0, 0);
        NGE_I32(pvars, 0x220) = 0;
        return;
    }

    if (type != 0) {
        if (type == 2) {
            unsigned int ignored;
            guberEventReadBytes_Metropolis(event, &ignored, 4);
        } else if (type == 3) {
            int node;
            int value;
            guberEventReadBytes_Metropolis(event, &node, 4);
            guberEventReadBytes_Metropolis(event, &value, 4);
            teamControlActivatePathNode_Metropolis(node, value);
        }
        return;
    }

    if (NGE_I32(pvars, 0x204) == 0) {
        int orderedTick = event->orderOrTick + (int)(header >> 13);
        unsigned int target;
        Moby *resolved = 0;

        if (orderedTick <= NGE_I32(pvars, 0x21C))
            return;
        NGE_I32(pvars, 0x21C) = orderedTick;
        guberEventReadBytes_Metropolis(event, pvars + 0x200, 4);
        target = NGE_U32(pvars, 0x200);
        if (target != 0xFFFFFFFFu) {
            if (((target >> 24) & 0xFu) == 3) {
                VehicleChild *child = vehicleChildFindByHandle_Metropolis(target);
                resolved = child->owner;
            } else {
                unsigned char *object =
                    (unsigned char *)vaGuberGetObjectByUID_Metropolis((int)target);
                if (object != 0) {
                    unsigned char *vtable = NGE_PTR(object, 0x14);
                    Moby *(*getObject)(void *) =
                        *(Moby *(**)(void *))(vtable + 0x10);
                    resolved = getObject(object);
                }
            }
        }
        NGE_PTR(pvars, 0x220) = (unsigned char *)resolved;
        if (resolved != 0) {
            mobySetStateAndRememberPrevious_Metropolis(
                moby, moby->state == 1 ? 2 : 4, -1);
            return;
        }
        if (NGE_I32(pvars, 0x230) != 0) {
            if (moby->state != 3) {
                mobySetStateAndRememberPrevious_Metropolis(moby, 3, -1);
                NGE_I32(pvars, 0x228) = 0;
                return;
            }
        } else if (moby->state != 1) {
            mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
        }
        NGE_I32(pvars, 0x228) = 0;
    }
}
