/* Player construction and vehicle unlinking (Task 13, semantic reconstruction -- not linked).
 *
 * ## The player structure is 0x4dc0 bytes
 *
 * `playerClearAndInitRemoteStruct` opens with `memFill32(p, 0, 0x4DC0)`, which
 * settles a size that had been unknown through three clusters of readers. 19,904
 * bytes, which is why offsets like +0x2558 and +0x4d84 are legal and why the far
 * reads in the guber and moby work never looked bounded.
 *
 * ## +0x2530 and +0x2534 point INSIDE the player
 *
 * Both are initialised to interior addresses -- `p + 0x4300` and `p + 0x4760`.
 * They are embedded sub-structures reached through a pointer, not links to
 * separately allocated objects.
 *
 * That reframes a reader recorded earlier. `ammoPickupCanBeCollectedByPlayer`
 * tests `p->+0x2530 != 0` before dereferencing it; since construction always sets
 * it to an interior address, the pointer is non-null for the whole life of an
 * initialised player. The check is defensive, not a real branch -- and the byte it
 * guards, `+0x27b` on the sub-structure, is simply `p + 0x457b`.
 */

extern void memFill32_Metropolis(void *dst, unsigned int value, int bytes);
extern void playerInstallBaseVtable_Metropolis(void *player);

/* Table installed at +0x14. Same offset the guber objects use for their function
 * table, but this is a player, so nothing is claimed about the two being related. */
extern void *g_playerSecondaryVtable_39E2E8;   /* 0x39e2e8 */

#define PLAYER_STRUCT_BYTES 0x4DC0
#define PLAYER_SUBSTRUCT_A  0x4300   /* pointed to by +0x2530 */
#define PLAYER_SUBSTRUCT_B  0x4760   /* pointed to by +0x2534 */

/* playerClearAndInitRemoteStruct  23 instructions
 * contract : (void *player) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : the whole structure is zeroed first, so every field not explicitly
 *            set below starts at 0. That is worth stating because it makes "field
 *            X is zero" uninformative about intent everywhere else in the player
 *            cluster -- zero is the default, not a chosen value.
 */
void playerClearAndInitRemoteStruct_Metropolis(void *player)
{
    unsigned char *p = (unsigned char *)player;

    memFill32_Metropolis(p, 0, PLAYER_STRUCT_BYTES);
    playerInstallBaseVtable_Metropolis(p);

    *(void **)(p + 0x14) = &g_playerSecondaryVtable_39E2E8;
    *(void **)(p + 0x2530) = p + PLAYER_SUBSTRUCT_A;
    *(void **)(p + 0x2534) = p + PLAYER_SUBSTRUCT_B;

    *(p + PLAYER_SUBSTRUCT_B + 0x557) = 0xFF;
    *(int *)(p + 0x24AC) = 0;
}

/* The vehicle link at +0x2528, written by vehicleChildAttachPilot,
 * vehicleChildAttachPassenger and their detach counterparts -- which is how the
 * field is named at all. +0x254c travels with it and distinguishes the role. */
#define PLAYER_VEHICLE_CHILD 0x2528
#define PLAYER_VEHICLE_ROLE  0x254C

/* Attested directly by the attach functions. 3 and 4 share their lanes; see the
 * note on playerClearVehicleChildPendingState below. */
#define PLAYER_VEHICLE_ROLE_PILOT     5
#define PLAYER_VEHICLE_ROLE_PASSENGER 6

/* Vehicle-side occupant slots, written by the same attach functions. */
#define VEHICLE_PILOT_PLAYER     0x2D8
#define VEHICLE_PASSENGER_PLAYER 0x2DC

/* Base-executable global holding a player SLOT index.
 *
 * Recorded in semantic/guber/object_lifecycle.c as
 * g_guberMasterHandleSentinel_1A5E58 with its meaning marked opaque. This function
 * compares it against a wrapped slot index, so it is an index in player-slot
 * space. That in turn means GuberMobyObject.masterHandle -- which
 * guberMobyApplyMasterTransfer compares against this same global -- is a slot
 * index too, matching what masterPeer was independently shown to be.
 */
extern int g_localPlayerSlot_1A5E58;   /* 0x1a5e58 */

/* playerClearVehicleChildPendingState  41 instructions
 * contract : (void *player, int slot) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none for roles 5 and 6. Roles 3 and 4 are grouped with them by this
 *            function, but their setters have not been found.
 *
 * RESOLVED since this file was written. vehicleChildAttachPilot writes
 * +0x254c = 5 together with vehicle +0x2d8 = player; vehicleChildAttachPassenger
 * writes +0x254c = 6 together with vehicle +0x2dc = player. So:
 *
 *   role 5   pilot,     vehicle +0x2d8 holds the pilot
 *   role 6   passenger, vehicle +0x2dc holds the passenger
 *
 * and the grouping below follows exactly -- {3,5} clear +0x2d8, {4,6} clear
 * +0x2dc -- so 3 and 4 sit in the pilot and passenger lanes respectively. This
 * function's generated name calls them "pending", which fits, but that name came
 * from the labelling pass rather than from evidence, so the pairing is recorded
 * and the "pending" reading is not asserted.
 *
 * Both attach functions also set the player state to PLAYER_STATE_VEHICLE through
 * player vtable slot +0x34, which the ROM confirms holds vaSetPlayerStateFunc.
 *
 * Detaches the player from its vehicle, clearing a different field on the vehicle
 * depending on the role, and clearing a flag on the vehicle only when the slot
 * being processed is the one the global names.
 *
 * The slot argument is incremented and WRAPPED at 8 before use -- `slti` against 8
 * then `movz` to zero. So the comparison is against the *next* slot cyclically,
 * not the one passed in. Easy to normalise away by accident; preserved.
 *
 * The three read-modify-writes on vehicle +0x2f8 are done as three separate
 * load/modify/store sequences, each re-loading +0x2528 first, rather than one
 * combined mask. Preserved as written -- collapsing them would be correct in
 * isolation but changes what a concurrent reader of +0x2f8 could observe.
 */
void playerClearVehicleChildPendingState_Metropolis(void *player, int slot)
{
    unsigned char *p = (unsigned char *)player;
    unsigned char *vehicle;
    int nextSlot = slot + 1;
    int role;

    if (nextSlot >= 8) {
        nextSlot = 0;
    }

    vehicle = *(unsigned char **)(p + PLAYER_VEHICLE_CHILD);
    if (vehicle == 0) {
        return;
    }

    role = *(int *)(p + PLAYER_VEHICLE_ROLE);

    if (role == PLAYER_VEHICLE_ROLE_PILOT || role == 3) {
        *(int *)(vehicle + VEHICLE_PILOT_PLAYER) = 0;

        if (g_localPlayerSlot_1A5E58 == nextSlot) {
            vehicle = *(unsigned char **)(p + PLAYER_VEHICLE_CHILD);
            *(unsigned int *)(vehicle + 0x2F8) |= 0x4;

            vehicle = *(unsigned char **)(p + PLAYER_VEHICLE_CHILD);
            *(unsigned int *)(vehicle + 0x2F8) |= 0x2;

            vehicle = *(unsigned char **)(p + PLAYER_VEHICLE_CHILD);
            *(unsigned int *)(vehicle + 0x2F8) &= 0xFFFFFFDFu;
        }
        *(int *)(p + PLAYER_VEHICLE_ROLE) = 0;
    } else if (role == PLAYER_VEHICLE_ROLE_PASSENGER || role == 4) {
        *(int *)(vehicle + VEHICLE_PASSENGER_PLAYER) = 0;
        *(int *)(p + PLAYER_VEHICLE_ROLE) = 0;
    } else {
        *(int *)(p + PLAYER_VEHICLE_ROLE) = 0;
    }

    *(void **)(p + PLAYER_VEHICLE_CHILD) = 0;
}
