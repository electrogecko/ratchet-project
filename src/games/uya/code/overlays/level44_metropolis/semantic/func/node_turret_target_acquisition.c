/* Node/anti-vehicle-turret target discovery and cached-target validation.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

extern void *D_2594A0[8];

extern int playerIsActiveOrRecentlyUpdated_Metropolis(void *player);
extern int mobyIsHovershipOwnerOClass107e_Metropolis(Moby *moby);
extern float vecDistanceSquared_Metropolis(
    const float *first, const float *second);
extern int vaCollLineFix_Metropolis(
    const float *start, const float *end, int mask,
    Moby *ignoredMoby, int mode);
extern int vaGuberGetUID_Metropolis(Moby *moby);
extern unsigned char *vaGuberGetObjectByMoby_Metropolis(Moby *moby);
extern unsigned char *vaGuberGetObjectByUID_Metropolis(int uid);
extern unsigned char *vehicleChildFindByOwner_Metropolis(Moby *owner);
extern unsigned char *vehicleChildFindByHandle_Metropolis(int handle);
extern int playerDecodeStateMarker_Metropolis(unsigned char *marker);

#define NT_PTR(base, offset) \
    (*(void **)((unsigned char *)(base) + (offset)))
#define NT_I32(base, offset) \
    (*(int *)((unsigned char *)(base) + (offset)))
#define NT_U32(base, offset) \
    (*(unsigned int *)((unsigned char *)(base) + (offset)))
#define NT_F32(base, offset) \
    (*(float *)((unsigned char *)(base) + (offset)))
#define NT_U8(base, offset) \
    (*(unsigned char *)((unsigned char *)(base) + (offset)))

typedef Moby *(*NodeTurretGetMobyCallback)(void *guber);

static Moby *nodeTurretGetMobyFromGuber(unsigned char *guber)
{
    unsigned char *callbacks = (unsigned char *)NT_PTR(guber, 0x14);
    NodeTurretGetMobyCallback getMoby =
        *(NodeTurretGetMobyCallback *)(callbacks + 0x10);
    return getMoby(guber);
}

/* nodeOrTurretFindPlayerVehicleTarget_Metropolis  108 instructions
 * contract : find the nearest clear-line enemy player/player-vehicle target
 *            inside its target-class radius
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : player/vehicle pointers and team slots are trusted; line-fix has a
 *            restored fifth t0 argument omitted by Ghidra
 *
 * ## TWO RADII SHARE ONE NEAREST-DISTANCE ACCUMULATOR
 * pVar +0x250 is the ordinary close radius and +0x25c the hovership radius.
 * Their squares seed the larger current-best threshold. Each candidate still
 * has to beat its own class-specific square, so the larger seed only permits
 * both classes to participate in one nearest-target comparison.
 *
 * ## VEHICLE CHILD +0x2528 REPLACES THE PLAYER MOBY WITH ITS OWNER
 * Otherwise player +0x2524 supplies the moby. Target xyz comes from the moby's
 * +0x00 bounding-sphere quad scaled by 2^-10, with W forced to zero. A candidate
 * must be active/recent, have a different +0x2548 team value, beat both distance
 * tests, and produce `vaCollLineFix(...) == 0`. Ghidra inverted this last test;
 * the assembly's `bnezl` skips candidate publication on nonzero collision.
 */
Moby *nodeOrTurretFindPlayerVehicleTarget_Metropolis(
    Moby *moby, void *pvarPointer, const float *origin)
{
    unsigned char *pvars = (unsigned char *)pvarPointer;
    int linkedTeam = NT_I32(pvars, 0x22C);
    float closeSquared;
    float vehicleSquared;
    float bestDistance;
    Moby *best = 0;
    int i;

    (void)moby;
    if (linkedTeam == -2) {
        return 0;
    }

    closeSquared = NT_F32(pvars, 0x250) * NT_F32(pvars, 0x250);
    vehicleSquared = NT_F32(pvars, 0x25C) * NT_F32(pvars, 0x25C);
    bestDistance = vehicleSquared < closeSquared
        ? closeSquared : vehicleSquared;

    for (i = 0; i < 8; ++i) {
        unsigned char *player = (unsigned char *)D_2594A0[i];
        Moby *target;
        unsigned char *vehicleChild;
        int isHovership = 0;
        float targetPoint[4];
        float distance;
        float targetLimit;

        if (player == 0 || NT_I32(player, 0x2548) == linkedTeam ||
            !playerIsActiveOrRecentlyUpdated_Metropolis(player)) {
            continue;
        }

        vehicleChild = (unsigned char *)NT_PTR(player, 0x2528);
        target = (Moby *)NT_PTR(player, 0x2524);
        if (vehicleChild != 0) {
            target = (Moby *)NT_PTR(vehicleChild, 0x2D0);
            isHovership = mobyIsHovershipOwnerOClass107e_Metropolis(target);
        }

        targetPoint[0] = target->bSphere[0] * 0.0009765625f;
        targetPoint[1] = target->bSphere[1] * 0.0009765625f;
        targetPoint[2] = target->bSphere[2] * 0.0009765625f;
        targetPoint[3] = 0.0f;
        distance = vecDistanceSquared_Metropolis(origin, targetPoint);
        targetLimit = isHovership ? vehicleSquared : closeSquared;

        if (distance < bestDistance && distance < targetLimit &&
            vaCollLineFix_Metropolis(
                origin, targetPoint, 0x12, target, 0) == 0) {
            bestDistance = distance;
            best = target;
        }
    }

    return best;
}

static int nodeTurretVehicleCandidateHandle(
    unsigned char *child, int linkedTeam)
{
    Moby *owner = (Moby *)NT_PTR(child, 0x2D0);
    unsigned char *pilot;
    unsigned char *passenger;

    if ((unsigned char)owner->unk_bc[0] == 7 ||
        (unsigned char)owner->unk_bc[0] == 10) {
        return -1;
    }

    pilot = (unsigned char *)NT_PTR(child, 0x2D8);
    passenger = (unsigned char *)NT_PTR(child, 0x2DC);
    if (pilot == 0) {
        if (passenger != 0 && NT_I32(passenger, 0x2548) != linkedTeam) {
            return NT_I32(child, 0x00);
        }
        return -1;
    }
    if (NT_I32(pilot, 0x2548) == linkedTeam) {
        return -1;
    }
    if (passenger == 0 || NT_I32(passenger, 0x2548) != linkedTeam) {
        return NT_I32(child, 0x00);
    }
    return -1;
}

/* nodeOrTurretFindTargetUid_Metropolis  188 instructions
 * contract : select one clear player/vehicle candidate and return its network
 *            handle when its guber type and team/state gates permit targeting
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : retail inlines two obfuscated player-state decoders and dispatches
 *            the guber nibble through an eight-entry jump table
 *
 * ## SELECTION RUNS ONLY WITHOUT A TARGET, OR WHEN FORCE IS NONZERO
 * Team sentinel -2 also suppresses it. The paired turret at pVar +0x258 has
 * collision pointer +0x98 temporarily nulled around the nearest-target search,
 * then restored even when no candidate is found.
 *
 * ## ONLY GUBER TYPES ZERO AND THREE CAN SUCCEED
 * Type zero is rejected when pVar +0x230 is nonzero, team +0x2548 matches,
 * secondary state is 20, primary state is 49, or computed UID is -1; success
 * returns the guber object's word +0x00. Type three resolves the vehicle child,
 * rejects owner substates 7/10, and accepts only enemy occupied-seat patterns;
 * success returns child word +0x00. Every other type returns -1.
 */
int nodeOrTurretFindTargetUid_Metropolis(Moby *moby, int force)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    int linkedTeam = NT_I32(pvars, 0x22C);
    float origin[4];
    Moby *paired;
    void *savedCollision;
    Moby *candidate;
    unsigned char *guber;
    int uid;
    int type;

    origin[0] = moby->position[0];
    origin[1] = moby->position[1];
    origin[2] = moby->position[2] + 0.5f;
    origin[3] = moby->position[3];

    if ((NT_I32(pvars, 0x200) != -1 && force == 0) || linkedTeam == -2) {
        return -1;
    }

    paired = (Moby *)NT_PTR(pvars, 0x258);
    savedCollision = NT_PTR(paired, 0x98);
    NT_PTR(paired, 0x98) = 0;
    candidate = nodeOrTurretFindPlayerVehicleTarget_Metropolis(
        moby, pvars, origin);
    NT_PTR(paired, 0x98) = savedCollision;
    if (candidate == 0) {
        return -1;
    }

    uid = vaGuberGetUID_Metropolis(candidate);
    guber = vaGuberGetObjectByMoby_Metropolis(candidate);
    if (guber == 0) {
        return -1;
    }
    type = guber[3] & 0x0F;

    if (type == 0) {
        if (NT_I32(pvars, 0x230) == 0 &&
            NT_I32(guber, 0x2548) != linkedTeam &&
            playerDecodeStateMarker_Metropolis(guber + 0x19E6) != 0x14 &&
            playerDecodeStateMarker_Metropolis(guber + 0x19E4) != 0x31 &&
            uid != -1) {
            return NT_I32(guber, 0x00);
        }
        return -1;
    }

    if (type == 3) {
        unsigned char *child = vehicleChildFindByOwner_Metropolis(candidate);
        return nodeTurretVehicleCandidateHandle(child, linkedTeam);
    }
    return -1;
}

/* nodeOrTurretValidateOrFindTargetUid_Metropolis  145 instructions
 * contract : validate cached pVar +0x200 by type, activity/team/state, and
 *            class-specific distance; force a replacement search on failure
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : type-three lookup and both occupant activity calls trust the
 *            returned child; type-zero guber callbacks/player pointers are trusted
 *
 * ## TYPE THREE VALIDATES AN ACTIVE OCCUPIED VEHICLE
 * The child owner must avoid substates 7/10, at least one seat must be occupied,
 * and pilot or passenger must pass the active/recent helper. Type zero resolves
 * through the guber callback, then requires player +0x90, secondary state not
 * 20, a +0x2548 team different from pVar +0x22c, and active/recent status.
 *
 * ## DISTANCE LIMIT DEPENDS ON THE RESOLVED MOBY CLASS
 * Hovership owner 0x107e uses squared threshold pVar +0x20c; all others use
 * +0x254. Ordered `threshold < squaredDistance` invalidates. A failed handle or
 * target always tail-calls the full selector with force one.
 */
unsigned int nodeOrTurretValidateOrFindTargetUid_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    unsigned int handle = NT_U32(pvars, 0x200);
    unsigned int type = (handle >> 24) & 0x0F;
    Moby *target = 0;
    float threshold;

    if (type == 3) {
        unsigned char *child = vehicleChildFindByHandle_Metropolis(handle);
        int pilotActive = playerIsActiveOrRecentlyUpdated_Metropolis(
            NT_PTR(child, 0x2D8));
        int passengerActive = playerIsActiveOrRecentlyUpdated_Metropolis(
            NT_PTR(child, 0x2DC));
        Moby *owner = (Moby *)NT_PTR(child, 0x2D0);
        unsigned char ownerSubstate = (unsigned char)owner->unk_bc[0];

        if (ownerSubstate != 7 && ownerSubstate != 10 &&
            (NT_PTR(child, 0x2D8) != 0 || NT_PTR(child, 0x2DC) != 0) &&
            (pilotActive != 0 || passengerActive != 0)) {
            target = owner;
        }
    } else {
        unsigned char *guber = vaGuberGetObjectByUID_Metropolis(handle);
        if (guber != 0) {
            target = nodeTurretGetMobyFromGuber(guber);
        }
        if (target != 0 && type == 0) {
            unsigned char *player =
                (unsigned char *)NT_PTR(target, 0x90);
            if (player == 0 ||
                playerDecodeStateMarker_Metropolis(player + 0x19E6) == 0x14 ||
                NT_I32(player, 0x2548) == NT_I32(pvars, 0x22C) ||
                !playerIsActiveOrRecentlyUpdated_Metropolis(player)) {
                target = 0;
            }
        }
    }

    if (target == 0) {
        handle = 0xFFFFFFFFu;
    } else {
        float distance = vecDistanceSquared_Metropolis(
            target->position, moby->position);
        threshold = mobyIsHovershipOwnerOClass107e_Metropolis(target)
            ? NT_F32(pvars, 0x20C) : NT_F32(pvars, 0x254);
        if (threshold < distance) {
            handle = 0xFFFFFFFFu;
        }
    }

    if (handle == 0xFFFFFFFFu) {
        handle = (unsigned int)nodeOrTurretFindTargetUid_Metropolis(moby, 1);
    }
    return handle;
}
