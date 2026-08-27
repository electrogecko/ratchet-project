/* Moby ownership resolution (Task 13, semantic reconstruction -- not linked).
 *
 * ## This resolves the Moby +0x90 conflict, and the answer is "both"
 *
 * `semantic/moby/state.c` recorded an unresolved disagreement about +0x90:
 * `guberMobyAttachToMoby` (a byte-exact linked shelf) writes a GuberMobyObject
 * POINTER there and horizon names the field `struct GuberMoby *`, while
 * `mobyGetDamagerFromUid90` passes it to `vaGuberGetObjectByUID`, which takes a
 * UID. One `lw`, not two, so it was not dereferencing a pointer to reach a uid.
 *
 * `mobyResolveOwningPlayerAndHandle` below writes `moby->+0x90 = player->+0x00`.
 *
 * And `player->+0x00` is a UID. `playerClearAndInitRemoteStruct` installs a vtable
 * at player +0x14 -- which is exactly `GuberObject.functions` -- so **the player
 * structure begins with a GuberObject header**, and its +0x00 is `uidWord`. That
 * also follows from guber family 0 being the player, established independently in
 * `attachedMobyTargetIsEligible`.
 *
 * So both readings were right and the field is **overloaded**:
 *
 *   written by guberMobyAttachToMoby         a GuberMobyObject pointer
 *   written by mobyResolveOwningPlayerAndHandle  an owning player's UID
 *
 * `mobyGetDamagerFromUid90` is correct for the second sense, and it is a vtable
 * slot -- slot 8, for several classes but not all. The disambiguation is therefore
 * **per class**, through the vtable: a class whose slot 8 is that function uses the
 * UID sense. Nothing checks the sense at runtime.
 *
 * That is worth stating as more than a curiosity. Two writers of different types to
 * one offset, with no tag, is exactly the shape that looks like a contradiction in
 * a static read and is not one. The lesson recorded in
 * .agents/rules/hazard_annotations.md -- prefer a writer over readers -- needed a
 * second turn here: it took BOTH writers, not one, and the conflict only dissolved
 * once a third fact (players are guber objects) arrived.
 */
#include "uya_overlay_types.h"

/* Player slot table -- 8 entries, sitting 0x20 below the guber family arrays. */
extern void *g_playerSlots[8];   /* 0x2494a0 */

extern void **vaGetMobyFunctions_Metropolis(void *moby);

/* Where a player records the moby it owns. Found by this function scanning for it,
 * so the offset is attested from the read side only. */
#define PLAYER_OWNED_MOBY 0x450

/* mobyResolveOwningPlayerAndHandle  19 instructions
 * contract : (Moby *m, void **outPlayer) -> void. Writes the owning player to
 *            *outPlayer, or null if no slot owns this moby.
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Linear scan of the eight player slots for one whose +0x450 is this moby. On a
 * match it caches that player's UID into moby +0x90 -- so the "Handle" in the name
 * is a guber UID, not a pointer.
 *
 * Note the asymmetry on failure: *outPlayer is set to null, but moby +0x90 is left
 * holding whatever it had. A caller that ignores outPlayer and trusts +0x90 would
 * read a stale UID. Not recorded as a hazard because the stale value is a UID and
 * guber UIDs carry a generation -- vaGuberGetObjectByUID checks it and returns
 * null on a mismatch, which is precisely what generational handles are for.
 */
void mobyResolveOwningPlayerAndHandle_Metropolis(Moby *m, void **outPlayer)
{
    int slot;

    for (slot = 0; slot < 8; slot++) {
        unsigned char *player = (unsigned char *)g_playerSlots[slot];

        if (player == 0) {
            continue;
        }
        if (*(void **)(player + PLAYER_OWNED_MOBY) != (void *)m) {
            continue;
        }

        *outPlayer = player;
        *(unsigned int *)((char *)m + 0x90) = *(unsigned int *)player;
        return;
    }
    *outPlayer = 0;
}

/* mobyGetOwnerPlayer  17 instructions
 * contract : (Moby *m) -> void *, null when m is null
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : dispatches through moby function-table slot +0x00. That is the third
 *            attested slot on this table, after +0x04 "give me your guber object"
 *            and +0x08. Unlike the guber object's table, the moby table's slots are
 *            being discovered one caller at a time.
 * note     : it does NOT use +0x90. Two different ways to reach an owner coexist --
 *            a virtual call here, a slot scan above -- which is further reason to
 *            treat +0x90 as a cache rather than the authority.
 */
void *mobyGetOwnerPlayer_Metropolis(Moby *m)
{
    void **funcs;
    void *(*getOwner)(Moby *);

    if (m == 0) {
        return 0;
    }
    funcs = vaGetMobyFunctions_Metropolis(m);
    getOwner = (void *(*)(Moby *))funcs[0];
    return getOwner(m);
}

extern void *vaGetMissionDef_Metropolis(int index);
extern int mobyApplyLinkedTransformState_Metropolis(Moby *m, void *state,
                                                    float *posIn, float *rotIn,
                                                    float *posOut, float *rotOut);

/* A player's own Moby, at player +0x2524. Read here through vaGetMissionDef(0) and
 * also by vehicleChildAttachPilot, so the offset is attested from two clusters. */
#define PLAYER_MOBY 0x2524

/* mobyCopyCurrentPlayerMobyLightState  17 instructions
 * contract : (Moby *m) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Copies the lighting doubleword from player 0's moby onto this one, doing nothing
 * if either the mission definition or that player's moby is absent.
 *
 * The copy is a single `ld`/`sd` pair at +0x38, which is `lights` (+0x38) and
 * `primaryColor` (+0x3c) moved together -- the same field pairing the colour
 * cluster established. A third independent confirmation, and the cleanest one:
 * here the two fields are copied wholesale with no masking to obscure the split.
 */
void mobyCopyCurrentPlayerMobyLightState_Metropolis(Moby *m)
{
    unsigned char *def = (unsigned char *)vaGetMissionDef_Metropolis(0);
    Moby *source;

    if (def == 0) {
        return;
    }
    source = *(Moby **)(def + PLAYER_MOBY);
    if (source == 0) {
        return;
    }

    m->lights = source->lights;
    m->primaryColor = source->primaryColor;
}

/* mobyAttitudeCheckAnchorObstruction  20 instructions
 * contract : (Moby *m, void *anchor) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Runs the linked transform against the anchor's state and, if it reports a hit,
 * sets bit 6 of the anchor's flag word at +0x94.
 *
 * Note the callee takes SIX arguments and the last four are two pairs of the same
 * two pointers -- `m + 0x10` and `m + 0xf0` are passed as both the input and the
 * output position and rotation. So the transform is applied in place, and the
 * duplicated arguments are how retail says so.
 *
 * Those two offsets are `position` (+0x10) and `rotation` (+0xf0) in horizon's
 * layout, which this corroborates: they are the two things a transform reads and
 * writes, passed adjacently.
 */
void mobyAttitudeCheckAnchorObstruction_Metropolis(Moby *m, void *anchor)
{
    unsigned char *a = (unsigned char *)anchor;
    void *state = *(void **)(a + 0x88);

    if (state == 0) {
        return;
    }

    if (mobyApplyLinkedTransformState_Metropolis(m, state,
                                                 m->position, m->rotation,
                                                 m->position, m->rotation) == 0) {
        return;
    }
    *(unsigned int *)(a + 0x94) |= 0x40;
}
