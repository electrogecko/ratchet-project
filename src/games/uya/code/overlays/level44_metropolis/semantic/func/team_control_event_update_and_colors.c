/* Team-control event handling, lifecycle update, and linked color propagation.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

typedef struct TeamControlEvent {
    unsigned int header;
    int orderOrTick;
} TeamControlEvent;

extern Moby *vaBEGIN_MOBY_PTR_Metropolis;
extern unsigned short **D_28EAA0;
extern int D_248618;
extern unsigned char *D_34F4EC;
extern unsigned char D_34F318[8];
extern int D_2498F0[2];
extern int *D_2412A0;
extern unsigned char *D_2417C0;
extern int D_1A5E58;
extern int D_34F4D4;
extern float D_34F4D8[2];
extern unsigned char D_246448[6];
extern float D_2477E0;

extern void guberEventReadBytes_Metropolis(
    void *event, void *destination, int size);
extern unsigned char *vaGetMissionDef_Metropolis(int playerIndex);
extern void playerQueueStateEventNotification_Metropolis(
    void *player, int eventType);
extern void vaSoundPlayByOClassFunc_Metropolis(
    int soundIndex, int oClass, Moby *moby, int soundId);
extern void teamControlActivatePathNode_Metropolis(int pathIndex, int teamValue);
extern void effectPathPulseChildrenForTeam_Metropolis(Moby *moby, int teamValue);
extern void teamControlNotifyLinkedMobies_Metropolis(
    Moby *moby, int teamValue, int cleanup);
extern void mobyTerrainInstanceUpdateBinding_Metropolis(
    Moby *moby, void *bindingPosition, int instanceGroup);
extern void mobyTerrainInstanceMarkNearestDirty_Metropolis(
    Moby *moby, int instanceGroup);
extern void vaMobyDeleteFunc_Metropolis(Moby *moby);
extern void guberMobyEnsureStatic_Metropolis(Moby *moby);
extern float randomFloatRange_Metropolis(float minimum, float maximum);
extern unsigned int vaColorLerpFunc_Metropolis(
    float amount, unsigned int from, unsigned int to);

#define TCP32(pvars, offset) (*(int *)((pvars) + (offset)))
#define TCPTR(pvars, offset) (*(void **)((pvars) + (offset)))
#define MOBYCOLOR(moby) (*(unsigned int *)((unsigned char *)(moby) + 0x78))

void teamControlRefreshLinkedMobyColors_Metropolis(Moby *moby, int force);

static unsigned int teamControlEndpointColor(const unsigned char *rgb)
{
    return 0x80000000u | (unsigned int)rgb[0]
        | ((unsigned int)rgb[1] << 8)
        | ((unsigned int)rgb[2] << 16);
}

/* teamControlHandleTeamEvent  207 instructions
 * contract : apply a type-zero team transition and fan its effects across state
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : event team/aux values index global arrays after only narrow unsigned
 *            checks; control percentages divide by an unchecked global total
 *
 * The previous control-slot team is captured before the new value is read.  The
 * handler updates transition counters/player notifications and sound, recomputes
 * optional two-team percentages across eight controls, mirrors the linked switch,
 * activates path nodes, pulses local-origin children, notifies eight links, forces
 * their target color, and refreshes terrain binding state.
 */
void teamControlHandleTeamEvent_Metropolis(Moby *moby, void *eventPointer)
{
    TeamControlEvent *event = (TeamControlEvent *)eventPointer;
    unsigned char *pvars = (unsigned char *)moby->pVar;
    int teamValue;
    int auxiliaryValue;
    int previousTeam = -1;
    int soundIndex = 1;
    int controlSlot;
    int index;

    if ((event->header & 0x0F) != 0)
        return;

    controlSlot = TCP32(pvars, 0x2C);
    if (controlSlot >= 0)
        previousTeam = *(int *)(D_34F4EC + controlSlot * 4 + 0xA8);

    TCP32(pvars, 0x20) = 0;
    TCP32(pvars, 0x24) = event->orderOrTick;
    guberEventReadBytes_Metropolis(event, &teamValue, 4);
    guberEventReadBytes_Metropolis(event, &auxiliaryValue, 4);

    if ((unsigned int)teamValue < 2u)
        ++D_2498F0[teamValue];

    for (index = 0; index < *D_2412A0; ++index) {
        unsigned char *player = vaGetMissionDef_Metropolis(index);
        unsigned int playerTeam = *(unsigned int *)(player + 0x2548);

        if (playerTeam == (unsigned int)teamValue) {
            soundIndex = 2;
            playerQueueStateEventNotification_Metropolis(player, 10);
        } else if (playerTeam == (unsigned int)previousTeam) {
            playerQueueStateEventNotification_Metropolis(player, 0x1C);
        }
    }

    vaSoundPlayByOClassFunc_Metropolis(soundIndex, 0x110, moby, 0x1C2F);
    if ((unsigned int)auxiliaryValue < 8u)
        ++D_34F318[auxiliaryValue];

    if (controlSlot >= 0) {
        int sameCount = 0;
        int otherCount = 0;
        int otherTeam = (teamValue + 1) % 2;

        *(int *)(D_34F4EC + controlSlot * 4 + 0xA8) = teamValue;
        for (index = 0; index < 8; ++index) {
            int value = *(int *)(D_34F4EC + index * 4 + 0xA8);

            if (value == teamValue)
                ++sameCount;
            else if (value == otherTeam)
                ++otherCount;
        }

        if (*(char *)(D_2417C0 + 0x196) != 0) {
            D_34F4D8[teamValue] = (float)sameCount / (float)D_34F4D4;
            D_34F4D8[otherTeam] = (float)otherCount / (float)D_34F4D4;
        }
    }

    if (TCP32(pvars, 0x3C) >= 0) {
        Moby *linkedSwitch =
            &vaBEGIN_MOBY_PTR_Metropolis[TCP32(pvars, 0x3C)];

        *(float *)linkedSwitch->pVar = teamValue == 0 ? 0.0f : 1.0f;
    }

    teamControlActivatePathNode_Metropolis(TCP32(pvars, 0x34), teamValue);
    if (TCP32(pvars, 0x38) >= 0 &&
        (int)((event->header >> 10) & 7u) == D_1A5E58) {
        effectPathPulseChildrenForTeam_Metropolis(
            &vaBEGIN_MOBY_PTR_Metropolis[TCP32(pvars, 0x38)], teamValue);
    }
    teamControlNotifyLinkedMobies_Metropolis(moby, teamValue, 0);
    teamControlRefreshLinkedMobyColors_Metropolis(moby, 1);
    mobyTerrainInstanceUpdateBinding_Metropolis(moby, pvars + 0x40, -1);
}

/* teamControlUpdate  125 instructions
 * contract : initialize an enabled controller or tear down every owned object
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : disabled teardown indexes the path table before validating its path;
 *            enabled control-slot lookup trusts eight moby indices
 *
 * State zero clears transition counters.  When the config byte at +0x18f is
 * zero it dirties terrain binding, deletes the linked switch and every listed
 * node, sends cleanup notifications, and deletes the controller.  Otherwise it
 * becomes static, finds itself in the eight control slots, enters state one, and
 * seeds white.  Live controllers always refresh colors and terrain binding.
 */
void teamControlUpdate_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    int index;

    if (moby->state == 0) {
        D_2498F0[0] = 0;
        D_2498F0[1] = 0;

        if (*(char *)(D_2417C0 + 0x18F) == 0) {
            int pathIndex = TCP32(pvars, 0x34);
            unsigned short *first;
            unsigned short *cursor;

            mobyTerrainInstanceMarkNearestDirty_Metropolis(moby, -1);
            if (TCP32(pvars, 0x3C) >= 0) {
                vaMobyDeleteFunc_Metropolis(
                    &vaBEGIN_MOBY_PTR_Metropolis[TCP32(pvars, 0x3C)]);
            }

            first = D_28EAA0[pathIndex];
            cursor = first;
            while ((pathIndex & 0xFF) != 0xFF &&
                   pathIndex <= D_248618 && cursor != 0) {
                Moby *node;

                if ((short)cursor[-1] < 0 && cursor != first)
                    break;
                node = &vaBEGIN_MOBY_PTR_Metropolis[*cursor & 0x7FFFu];
                if (node == 0)
                    break;
                vaMobyDeleteFunc_Metropolis(node);
                ++cursor;
            }

            teamControlNotifyLinkedMobies_Metropolis(moby, -1, 1);
            vaMobyDeleteFunc_Metropolis(moby);
            return;
        }

        guberMobyEnsureStatic_Metropolis(moby);
        TCP32(pvars, 0x2C) = -1;
        TCP32(pvars, 0x20) = 0;
        TCP32(pvars, 0x24) = 0;
        for (index = 0; index < 8; ++index) {
            int mobyIndex = *(int *)(D_34F4EC + index * 4 + 0x60);

            if (&vaBEGIN_MOBY_PTR_Metropolis[mobyIndex] == moby) {
                TCP32(pvars, 0x2C) = index;
                break;
            }
        }
        moby->state = 1;
        TCP32(pvars, 0x30) = (int)0x80FFFFFFu;
    }

    teamControlRefreshLinkedMobyColors_Metropolis(moby, 0);
    mobyTerrainInstanceUpdateBinding_Metropolis(moby, pvars + 0x40, -1);
}

/* teamControlRefreshLinkedMobyColors  240 instructions
 * contract : derive, animate, and propagate the controller's team color
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : linked switch and eight linked indices are trusted; force is the
 *            sole second argument despite the decompiler inventing a float lane
 *
 * Switch state defaults to 0.5, receives a 0.0001 upward bias above midpoint,
 * and clamps to 0..1. Endpoints select one of two RGB triples while exact midpoint
 * is white. Stable endpoint/midpoint colors retarget to quarter intensity (or
 * 0x803f3f3f); in-between states choose randomized white-to-team targets. Actual
 * color lerps by 0.07 and snaps when quantization would otherwise make no change.
 */
void teamControlRefreshLinkedMobyColors_Metropolis(Moby *moby, int force)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    const unsigned char *endpoint = &D_246448[0];
    float state = 0.5f;
    unsigned int desired = 0x80FFFFFFu;
    unsigned int actual;
    unsigned int next;
    int index;

    if (TCP32(pvars, 0x2C) < 0)
        return;

    if (TCP32(pvars, 0x3C) >= 0) {
        Moby *linked = &vaBEGIN_MOBY_PTR_Metropolis[TCP32(pvars, 0x3C)];

        state = *(float *)linked->pVar;
        if (state > 0.5f)
            state += 0.0001f;
        if (state > 1.0f)
            state = 1.0f;
        if (state < 0.0f)
            state = 0.0f;
    }

    if (state < 0.5f) {
        endpoint = &D_246448[0];
        desired = teamControlEndpointColor(endpoint);
    } else if (state > 0.5f) {
        endpoint = &D_246448[3];
        desired = teamControlEndpointColor(endpoint);
    }

    if (force != 0) {
        TCP32(pvars, 0x30) = (int)desired;
        MOBYCOLOR(moby) = desired;
    }

    actual = MOBYCOLOR(moby);
    if ((unsigned int)TCP32(pvars, 0x30) == actual &&
        (state == 0.0f || state == 0.5f || state == 1.0f)) {
        TCP32(pvars, 0x30) = (int)desired;
        if (desired == actual) {
            if (state == 0.5f) {
                desired = 0x803F3F3Fu;
            } else {
                desired = 0x80000000u
                    | ((unsigned int)(endpoint[0] >> 2))
                    | ((unsigned int)(endpoint[1] >> 2) << 8)
                    | ((unsigned int)(endpoint[2] >> 2) << 16);
            }
            TCP32(pvars, 0x30) = (int)desired;
        }
    } else if (state < 0.5f && state > 0.0f) {
        float amount = state + 0.5f +
            randomFloatRange_Metropolis(-D_2477E0, D_2477E0);

        if (amount > 1.0f)
            amount = 1.0f;
        if (amount < 0.5f)
            amount = 0.5f;
        desired = vaColorLerpFunc_Metropolis(
            amount, teamControlEndpointColor(&D_246448[0]), 0x80FFFFFFu);
        TCP32(pvars, 0x30) = (int)desired;
    } else if (state > 0.5f && state < 1.0f) {
        float amount = (1.0f - state) + 0.5f +
            randomFloatRange_Metropolis(-D_2477E0, D_2477E0);

        if (amount > 1.0f)
            amount = 1.0f;
        if (amount < 0.5f)
            amount = 0.5f;
        desired = vaColorLerpFunc_Metropolis(
            amount, teamControlEndpointColor(&D_246448[3]), 0x80FFFFFFu);
        TCP32(pvars, 0x30) = (int)desired;
    }

    actual = MOBYCOLOR(moby);
    next = vaColorLerpFunc_Metropolis(
        0.07f, actual, (unsigned int)TCP32(pvars, 0x30));
    if (next == actual)
        next = (unsigned int)TCP32(pvars, 0x30);
    MOBYCOLOR(moby) = next;

    for (index = 0; index < 8; ++index) {
        int linkedIndex = TCP32(pvars, index * 4);

        if (linkedIndex >= 0)
            MOBYCOLOR(&vaBEGIN_MOBY_PTR_Metropolis[linkedIndex]) = next;
    }
}
