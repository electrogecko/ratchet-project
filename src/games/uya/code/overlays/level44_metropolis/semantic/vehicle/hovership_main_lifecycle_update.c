/* Hovership owner lifecycle, occupancy, camera, and collision-mode update
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern Moby *vaBEGIN_MOBY_PTR_Metropolis;             /* 0x2485dc */
extern Moby *g_hovershipPrimaryOwner_Metropolis;      /* 0x247140 */
extern Moby *g_hovershipSecondaryOwner_Metropolis;    /* 0x247144 */
extern unsigned char *g_hovershipModeConfig_Metropolis; /* 0x2417c0 */
extern float vaGAME_CAMERA_Metropolis[4];             /* 0x25a040 */
extern int collisionCellOverrideMode_Metropolis;      /* 0x248210 */
extern unsigned char vaPlayerObfuscateAddr_Metropolis[]; /* 0x3b6fe0 */

extern void vaMobyDeleteFunc_Metropolis(Moby *moby);  /* 0x46a7b0 */
extern void vehicleChildSnapSpawnPosition_Metropolis(
    float unusedScale, Moby *moby, float *position);  /* 0x52ca30 */
extern void vehicleChildRegisterCallbacks_Metropolis(
    int classIndex, void *initCallback, void *updateCallback,
    void *syncCallback, void *substateCallback, void *manipCallback,
    void *pilotCameraCallback, void *pilotEffectCallback); /* 0x52c9e8 */
extern void *vehicleChildSpawn_Metropolis(
    float scale, int slot, Moby *owner, int unusedHandle,
    int resurrectTime, int flags);                    /* 0x52ad10 */
extern void mobyRegisterTrackedMoby_Metropolis(
    Moby *moby, int slot);                            /* 0x4dfe90 */
extern void hovershipUpdateManipulators_Metropolis(Moby *moby); /* 0x3f07c0 */
extern void cameraSetPlayerModeRequest_Metropolis(
    int playerIndex, int mode);                       /* 0x431920 */
extern void hovershipUpdateSoundState_Metropolis(Moby *moby); /* 0x3f33c8 */
extern float vecDistanceSquared_Metropolis(
    const float *a, const float *b);                  /* 0x4520d0 */
extern void mobyRefreshEffectFacingVector_Metropolis(Moby *moby); /* 0x476ed8 */
extern unsigned char *vaGetMissionDef_Metropolis(int playerIndex); /* 0x4dfbe8 */

extern void hovershipChildInit_Metropolis(Moby *moby);             /* 0x3f01e0 */
extern void hovershipChildUpdate_Metropolis(Moby *moby);           /* 0x3f0220 */
extern void hovershipChildSync_Metropolis(void);                   /* 0x3f03b8 */
extern void hovershipChildCameraVectorCallback_Metropolis(void);   /* 0x3f0750 */
extern void hovershipUpdateManipulatorCallback_Metropolis(Moby *); /* 0x3f0770 */
extern void hovershipChildPilotCameraCallback_Metropolis(void);    /* 0x3f2ac0 */
extern void hovershipChildPilotEffectCallback_Metropolis(Moby *);  /* 0x3f3218 */

static unsigned int hovershipDecodeSecondaryState(const unsigned char *field)
{
    unsigned char decoded[8];
    unsigned int marker = *field;
    unsigned int address = (unsigned int)(unsigned long)field;
    unsigned int row;
    unsigned int key;
    int i;

    if (marker == 0)
        return 0;
    row = (address - marker) & 7;
    for (i = 0; i < 8; ++i) {
        decoded[i] = vaPlayerObfuscateAddr_Metropolis[
            marker + 1 + ((row + i * 5) & 7) * 255];
    }
    key = *(unsigned int *)&decoded[0] ^ address;
    return *(unsigned int *)&decoded[4] ^ key;
}

/* hovershipUpdate_Metropolis  254 instructions
 * contract : initialize or maintain one hovership owner and publish local collision override
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : state byte +0x95 and several pvar fields are named only by their observed roles
 *
 * ## INITIALIZATION REGISTERS EIGHT CALLBACK LANES, NOT GHIDRA'S FOUR
 *
 * State type zero disables collision and sets bits 0x41 on every valid entry in the 18-word
 * pvar +0x308 table, snaps the spawn position, raises Z by one, and registers seven callbacks
 * after class index one. The child spawn receives `(2.5,1,moby,-1,0xe10,0x08000000)` across
 * f12/a0-a3/t0. Ghidra drops the last four callback pointers and the spawn flags.
 *
 * The 2.5 float is also marshalled into `vehicleChildSnapSpawnPosition`, although that callee
 * never reads f12. Its collision snap still mutates the position before the explicit +1 Z.
 *
 * ## THE TWO GLOBAL OWNER SLOTS HAVE A NONSTANDARD REPLACEMENT RULE
 *
 * An empty primary receives this moby. A nonempty primary with empty secondary keeps primary
 * and stores this moby in secondary. Once both are nonnull, each new initialization replaces
 * primary while leaving secondary untouched.
 *
 * ## POST-SWITCH LOGIC USES THE CHILD POINTER CACHED BEFORE INITIALIZATION
 *
 * Retail loads pvar +0x384 before dispatching state +0x95. The newly spawned child is therefore
 * not seen by the same frame's occupancy section. State type two trusts that cached child and
 * dereferences passenger +0x2dc without a child-null guard before releasing camera ownership.
 *
 * ## SELECTED PLAYER STATE 0X14 IS THE ONLY INVALIDATING VALUE
 *
 * Child +0x328 transfers its low byte once into pvar +0x382, then clears the whole source word.
 * Either active occupant immediately publishes collision override two. A nonzero +0x382 selects
 * `vaGetMissionDef(value-1)` (actually a Player); only a nonnull player with +0x2d0 set is decoded.
 * Decoded secondary state other than 0x14 clears the selection and override and returns. State
 * 0x14—or a missing/unlinked player—publishes override two. A zero selection does not reset a
 * previous override on the ordinary path.
 */
void hovershipUpdate_Metropolis(Moby *moby)
{
    unsigned char *mobyBytes = (unsigned char *)moby;
    unsigned char *pvars = (unsigned char *)moby->pVar;
    unsigned char *cachedChild;
    unsigned int selectedPlayer;

    if (pvars[0x62] == 1) {
        vaMobyDeleteFunc_Metropolis(moby);
        return;
    }

    cachedChild = *(unsigned char **)(pvars + 0x384);
    switch (mobyBytes[0x95]) {
    case 0: {
        int i;
        void *child;

        for (i = 0; i < 18; ++i) {
            int index = *(int *)(pvars + 0x308 + i * 4);

            if (index != -1) {
                unsigned char *tracked =
                    (unsigned char *)vaBEGIN_MOBY_PTR_Metropolis + index * 0x100;
                *(void **)(tracked + 0x98) = 0;
                *(unsigned short *)(tracked + 0x34) |= 0x41;
            }
        }

        moby->drawDist = 0x1FF;
        moby->updateDist = (char)0xFF;
        if (g_hovershipPrimaryOwner_Metropolis == 0) {
            g_hovershipPrimaryOwner_Metropolis = moby;
        } else if (g_hovershipSecondaryOwner_Metropolis == 0) {
            g_hovershipSecondaryOwner_Metropolis = moby;
        } else {
            g_hovershipPrimaryOwner_Metropolis = moby;
        }

        vehicleChildSnapSpawnPosition_Metropolis(
            2.5f, moby, moby->position);
        moby->position[2] += 1.0f;
        *(void **)pvars = pvars + 0x30;
        moby->modeBits |= 0x5820;
        *((unsigned char *)moby->pClass + 0x46) = 5;
        vehicleChildRegisterCallbacks_Metropolis(
            1,
            (void *)hovershipChildInit_Metropolis,
            (void *)hovershipChildUpdate_Metropolis,
            (void *)hovershipChildSync_Metropolis,
            (void *)hovershipChildCameraVectorCallback_Metropolis,
            (void *)hovershipUpdateManipulatorCallback_Metropolis,
            (void *)hovershipChildPilotCameraCallback_Metropolis,
            (void *)hovershipChildPilotEffectCallback_Metropolis);
        child = vehicleChildSpawn_Metropolis(
            2.5f, 1, moby, -1, 0xE10, 0x08000000);
        *(void **)(pvars + 0x384) = child;
        moby->guberMoby = child;
        mobyBytes[0xBE] &= 0xE7;
        mobyRegisterTrackedMoby_Metropolis(moby, -1);
        hovershipUpdateManipulators_Metropolis(moby);

        if (*(int *)(pvars + 0x3D0) != 0
            && *(signed char *)(g_hovershipModeConfig_Metropolis + 0x189) == 0)
            *(int *)(pvars + 0x3D0) = 0;
        if (*(int *)(pvars + 0x3D0) == 0)
            mobyBytes[0xBC] = 8;

        pvars[0x433] = 0xFF;
        *(int *)(pvars + 0x434) = 2;
        pvars[0x432] = 0xFF;
        pvars[0x430] = 0xFF;
        pvars[0x431] = 0xFF;
        *(int *)(pvars + 0x438) = 0;
        pvars[0x382] = 0;
        break;
    }
    case 2:
        if (*(void **)(cachedChild + 0x2DC) == 0
            && *(int *)(pvars + 0x3AC) >= 0) {
            collisionCellOverrideMode_Metropolis = 0;
            cameraSetPlayerModeRequest_Metropolis(
                *(int *)(pvars + 0x3AC), 0);
            moby->opacity = 0x80;
            moby->modeBits &= 0xF7FF;
            *(int *)(pvars + 0x3AC) = -1;
        }
        break;
    default:
        break;
    }

    hovershipUpdateSoundState_Metropolis(moby);
    if (mobyBytes[0xBC] != 10
        && moby->drawn != 0
        && vecDistanceSquared_Metropolis(
               vaGAME_CAMERA_Metropolis, moby->position) < 484.0f) {
        mobyRefreshEffectFacingVector_Metropolis(moby);
        moby->shadowIndex = 20;
    }

    if (cachedChild != 0) {
        unsigned char *occupant;

        if (*(int *)(cachedChild + 0x328) != 0) {
            pvars[0x382] = cachedChild[0x328];
            *(int *)(cachedChild + 0x328) = 0;
        }
        occupant = *(unsigned char **)(cachedChild + 0x2D8);
        if (occupant != 0 && occupant[0x1A14] != 0)
            collisionCellOverrideMode_Metropolis = 2;
        occupant = *(unsigned char **)(cachedChild + 0x2DC);
        if (occupant != 0 && occupant[0x1A14] != 0)
            collisionCellOverrideMode_Metropolis = 2;
    }

    selectedPlayer = pvars[0x382];
    if (selectedPlayer != 0) {
        unsigned char *player =
            vaGetMissionDef_Metropolis((int)selectedPlayer - 1);

        if (player != 0 && *(void **)(player + 0x2D0) != 0
            && hovershipDecodeSecondaryState(player + 0x19E6) != 0x14) {
            pvars[0x382] = 0;
            collisionCellOverrideMode_Metropolis = 0;
            return;
        }
        collisionCellOverrideMode_Metropolis = 2;
    }
}
