/* Hovership child activity, pose publication, and local occupant feedback.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

typedef struct HovershipQword {
    unsigned int word[4];
} HovershipQword;

extern float vecLength_Metropolis(const float *vector);
extern void vehicleChildCheckDeathBarrier_Metropolis(
    float barrier, void *child);
extern int hovershipUpdateChildCollisionAndEffects_Metropolis(Moby *moby);
extern int hovershipUpdateChildActivity_Metropolis(Moby *moby);
extern void hovershipUpdateFlightControl_Metropolis(Moby *moby);
extern void playerPlaySound_Metropolis(int sound, void *soundContext);
extern int vaSoundMobyPlayFunc_Metropolis(
    int sound, int flags, Moby *moby);

extern unsigned char D_24A040[];

#define HS_PTR(base, offset) \
    (*(void **)((unsigned char *)(base) + (offset)))
#define HS_U32(base, offset) \
    (*(unsigned int *)((unsigned char *)(base) + (offset)))
#define HS_F32(base, offset) \
    (*(float *)((unsigned char *)(base) + (offset)))
#define HS_U8(base, offset) \
    (*(unsigned char *)((unsigned char *)(base) + (offset)))

static void hovershipCopyQword(void *destination, const void *source)
{
    *(HovershipQword *)destination = *(const HovershipQword *)source;
}

static void hovershipPublishMobyPoseToLocalPlayer(
    unsigned char *player, const Moby *moby)
{
    unsigned char *playerMoby = (unsigned char *)HS_PTR(player, 0x2524);

    hovershipCopyQword(playerMoby + 0x10, moby->position);
    hovershipCopyQword(playerMoby + 0xF0, moby->rotation);
}

static void hovershipPublishActiveOccupantPosition(
    unsigned char *player, const Moby *moby)
{
    if (player != 0 && HS_U8(player, 0x1A14) != 0) {
        HS_F32(player, 0x2538) = moby->position[0];
        HS_F32(player, 0x253C) = moby->position[1];
        HS_F32(player, 0x2540) = moby->position[2];
    }
}

/* hovershipChildUpdate_Metropolis  102 instructions
 * contract : update flight/activity, child speed/death barrier, occupant moby
 *            poses, and current/target vehicle-child transforms
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : child, pClass, and occupant-local-moby pointers are trusted; the
 *            retail qword copies require R5900 lq/sq scheduling
 *
 * ## INACTIVE NETWORK PILOTS USE THE CHILD-ACTIVITY PATH
 * A primary pilot selects flight control when its local-active byte is set, or
 * when its network-player +0x1ac has bit four. Null pilots and inactive pilots
 * without that replicated flag use the damping/collision activity updater.
 *
 * ## +0x290 IS BOTH THE CHILD EFFECT VECTOR AND ITS SPEED SOURCE
 * The pVar qword is copied to child +0x270, its length is stored at +0x310, and
 * the child is checked against barrier 50. Pilot and passenger player-mobies
 * then mirror the owner position/rotation qwords whenever their pointers exist.
 *
 * ## FLAG FOUR ENABLES ACTIVE-OCCUPANT AND TARGET PUBLICATION
 * Active occupants additionally receive xyz at player +0x2538. Child target
 * pose +0x230/+0x240 is refreshed only under flag four; current pose
 * +0x250/+0x260 is refreshed unconditionally.
 */
void hovershipChildUpdate_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    unsigned char *child = (unsigned char *)HS_PTR(pvars, 0x384);
    unsigned char *pilot = (unsigned char *)HS_PTR(child, 0x2D8);
    unsigned char *passenger;
    int useFlightControl = 0;

    if (pilot != 0) {
        if (HS_U8(pilot, 0x1A14) != 0) {
            useFlightControl = 1;
        } else {
            unsigned char *networkPlayer =
                (unsigned char *)HS_PTR(pilot, 0x2558);
            if (networkPlayer != 0 &&
                (HS_U32(networkPlayer, 0x1AC) & 4) != 0) {
                useFlightControl = 1;
            }
        }
    }

    if (useFlightControl) {
        hovershipUpdateFlightControl_Metropolis(moby);
    } else {
        hovershipUpdateChildActivity_Metropolis(moby);
    }

    hovershipCopyQword(child + 0x270, pvars + 0x290);
    HS_F32(child, 0x310) = vecLength_Metropolis(
        (const float *)(child + 0x270));
    vehicleChildCheckDeathBarrier_Metropolis(50.0f, child);

    pilot = (unsigned char *)HS_PTR(child, 0x2D8);
    if (pilot != 0) {
        hovershipPublishMobyPoseToLocalPlayer(pilot, moby);
    }
    passenger = (unsigned char *)HS_PTR(child, 0x2DC);
    if (passenger != 0) {
        hovershipPublishMobyPoseToLocalPlayer(passenger, moby);
    }

    if ((HS_U32(child, 0x2F8) & 4) != 0) {
        hovershipPublishActiveOccupantPosition(pilot, moby);
        hovershipPublishActiveOccupantPosition(passenger, moby);
        hovershipCopyQword(child + 0x230, moby->position);
        hovershipCopyQword(child + 0x240, moby->rotation);
    }

    hovershipCopyQword(child + 0x250, moby->position);
    hovershipCopyQword(child + 0x260, moby->rotation);
}

static float hovershipDampAxis(float value)
{
    float damped = value - value * 0.050000004f;

    if ((damped < 0.0f ? -damped : damped) < 0.001f) {
        return 0.0f;
    }
    return damped;
}

/* hovershipUpdateChildActivity_Metropolis  80 instructions
 * contract : damp inactive controls, apply occupancy-dependent vertical fall,
 *            update collision/effects, and publish the child seat-active byte
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the collision/effect helper inherits a0 from entry in retail and
 *            the child pointer is dereferenced after it returns without a guard
 *
 * ## X/Y ALWAYS DECAY BY FIVE PERCENT WITH A STRICT 0.001 SNAP
 * Z uses the same damping only while a passenger exists. Otherwise it subtracts
 * 0.0027222224 once, and subtracts it a second time when a nonnull child has
 * neither passenger nor pilot. A null child therefore takes only one step.
 *
 * The child +0x300 byte is zero only when collision/effect update returns
 * nonzero and the resulting Z control is exactly zero; every other case writes
 * one. The helper's integer result is returned unchanged.
 */
int hovershipUpdateChildActivity_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    unsigned char *child = (unsigned char *)HS_PTR(pvars, 0x384);
    int collisionResult;

    HS_F32(pvars, 0x290) = hovershipDampAxis(HS_F32(pvars, 0x290));
    HS_F32(pvars, 0x294) = hovershipDampAxis(HS_F32(pvars, 0x294));

    if (child == 0 || HS_PTR(child, 0x2DC) == 0) {
        float z = HS_F32(pvars, 0x298) - 0.0027222224f;
        HS_F32(pvars, 0x298) = z;
        if (child != 0 &&
            HS_PTR(child, 0x2DC) == 0 &&
            HS_PTR(child, 0x2D8) == 0) {
            HS_F32(pvars, 0x298) = z - 0.0027222224f;
        }
    } else {
        HS_F32(pvars, 0x298) = hovershipDampAxis(
            HS_F32(pvars, 0x298));
    }

    collisionResult = hovershipUpdateChildCollisionAndEffects_Metropolis(moby);
    child = (unsigned char *)HS_PTR(pvars, 0x384);
    HS_U8(child, 0x300) =
        collisionResult != 0 && HS_F32(pvars, 0x298) == 0.0f ? 0 : 1;
    return collisionResult;
}

static void hovershipConfigureLocalImpactFeedback(int playerIndex)
{
    unsigned char *feedback = D_24A040 + playerIndex * 0x460;

    HS_F32(feedback, 0x20) = 0.5f;
    HS_U32(feedback, 0x28) = 30;
    HS_U32(feedback, 0x2C) = 0;
    HS_F32(feedback, 0x30) = 0.2f;
    HS_U32(feedback, 0x38) = 30;
    HS_U32(feedback, 0x2C) = 0;
    HS_F32(feedback, 0x40) = 0.02f;
    HS_U32(feedback, 0x48) = 30;
    HS_U32(feedback, 0x2C) = 0;
}

static int hovershipNotifyActiveOccupant(unsigned char *player)
{
    if (player == 0 || HS_U8(player, 0x1A14) == 0) {
        return -1;
    }

    playerPlaySound_Metropolis(0x12, HS_PTR(player, 0x2534));
    return HS_U8(player, 0x24C9);
}

/* hovershipChildPilotEffectCallback_Metropolis  108 instructions
 * contract : play local occupant impact feedback and the vehicle's sound six
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : local-player indices directly select an unchecked 0x460-byte
 *            feedback record; retail repeats every index load/store sequence
 *
 * ## PILOT AND PASSENGER RECEIVE THE SAME THREE-CHANNEL ENVELOPE
 * Each nonnull active-local occupant hears player sound 0x12 through +0x2534.
 * Its record at D_24A040 + localIndex*0x460 receives amplitudes 0.5, 0.2, and
 * 0.02 at +0x20/+0x30/+0x40, duration 30 at +0x28/+0x38/+0x48, and zero at
 * shared reset word +0x2c after each channel write. The moby sound (6,0) runs
 * regardless of occupant presence.
 */
void hovershipChildPilotEffectCallback_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    unsigned char *child = (unsigned char *)HS_PTR(pvars, 0x384);
    int localIndex;

    localIndex = hovershipNotifyActiveOccupant(
        (unsigned char *)HS_PTR(child, 0x2D8));
    if (localIndex >= 0) {
        hovershipConfigureLocalImpactFeedback(localIndex);
    }

    localIndex = hovershipNotifyActiveOccupant(
        (unsigned char *)HS_PTR(child, 0x2DC));
    if (localIndex >= 0) {
        hovershipConfigureLocalImpactFeedback(localIndex);
    }

    vaSoundMobyPlayFunc_Metropolis(6, 0, moby);
}
