/* 109d nearby player-owner attachment and popup/event side effects
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void *vaGetMissionDef_Metropolis(int playerIndex);                      /* 0x4dfbe8, returns Player */
extern int metropolisRecoveredDirectCall_003e67d8(int ownerHandle);             /* 0x3e67d8 */
extern float vecDistance3Squared_Metropolis(const float *a, const float *b);    /* 0x4520f8 */
extern unsigned char vaPlayerObfuscateAddr_Metropolis[];                        /* 0x3b6fe0 */
extern int playerStateEventBitIsSet_Metropolis(void *player, int bit);          /* 0x50c610 */
extern void playerQueueStateEventNotification_Metropolis(void *player, int bit); /* 0x50c718 */
extern void renderQueueScreenSpriteCallback_Metropolis(void *callback, void *owner); /* 0x44ba50 */
extern void effectActorShowPositiveTargetingPopup_Metropolis(void *owner);      /* 0x3e2f80 */
extern int effect109dStartCooldownForOwnerHandle_Metropolis(int ownerHandle);   /* existing helper */
extern void vaSoundPlayByOClassFunc_Metropolis(int sound, int flags, void *moby, int oClass); /* 0x4b7958 */
extern void metropolisRecoveredDirectCall_003e6880(void *moby, int playerUid); /* 0x3e6880 */
extern void effectActorQueueType4PayloadEvent_Metropolis(
    int actorUid, int recipientOrClient, void *moby);                           /* 0x3e36b0 */

extern int *g_vaMissionDefCount;                    /* 0x2412a0 -- pointer */
extern unsigned char *g_matchTeamControlTable;      /* 0x34f4ec -- pointer */
extern int g_effectLocalClientId;                    /* 0x1a5e58 */

typedef struct PopupRecord {
    int state;
    int timer;
    int duration;
    int pad[4];
} PopupRecord;
extern PopupRecord g_effectPositiveTargetingPopups[]; /* 0x3a18a0 */

#define MOBY_POSITION        0x0010
#define MOBY_PVAR            0x0068

#define PV_GROUP_ROLE        0x0264
#define PV_TARGET_SELECTOR   0x02C0
#define PV_ACTIVE_OWNER      0x0304
#define PV_ATTACH_EVENT      0x033E

#define PLAYER_UID           0x0000
#define PLAYER_MARKER_A      0x19E4
#define PLAYER_MARKER_B      0x19E6
#define PLAYER_LOCAL_MOBY    0x2524
#define PLAYER_LINK          0x2530
#define PLAYER_FLAGS_OBJECT  0x2534
#define PLAYER_INDEX         0x2544
#define PLAYER_BLOCK_FIELD   0x254C
#define PLAYER_OWNER_OBJECT  0x2558
#define LINK_MOUNTED         0x027B

static unsigned int effect109dDecodePlayerA5(const unsigned char *field)
{
    unsigned char buf[8];
    unsigned int marker = *field;
    unsigned int row;
    unsigned int key;
    int i, step;
    if (marker == 0) return 0;
    row = ((unsigned int)(field - (const unsigned char *)0) - marker) & 7;
    for (i = 0, step = 0; step < 40; i++, step += 5) {
        buf[i] = vaPlayerObfuscateAddr_Metropolis[
            ((row + step) & 7) * 255 + marker + 1];
    }
    key = *(unsigned int *)&buf[0] ^
          (unsigned int)(field - (const unsigned char *)0);
    return *(unsigned int *)&buf[4] ^ key;
}

/* effect109dTryAttachNearbyPlayerOwner  944 bytes / 236 instructions
 * contract : (void *moby, int actorUid) -> void
 * confidence: high
 * matchable: unlikely -- two obfuscated-state decodes, branch-likely loop exits, and popup globals
 * risks    : global table entry-one ownership meaning remains unresolved
 *
 * Runs only while active-owner `+0x304` is zero and only for group leader tag 0x539. The initial
 * eligibility helper receives the handle at global table `0x34f4ec` entry one, not a handle from
 * the iterated player (Ghidra attributes this load incorrectly). Per-player filtering then requires
 * a local moby within squared distance nine and absolute Z delta below five.
 *
 * Secondary state 0x14 and the mounted predicate (`link`, link byte `+0x27b`, primary state 0x31)
 * reject attachment. Event bit 0x15 and a popup are queued for popup states other than four/five.
 * With player flags bit `+0x1a4 & 0x10` and a successful owner cooldown, bit 0x10, sound ten, child
 * propagation, and a type-four actor event follow. The pvar event flag is always cleared after that
 * packet attempt.
 */
void effect109dTryAttachNearbyPlayerOwner_Metropolis(void *mobyPtr, int actorUid)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *p = *(unsigned char **)(moby + MOBY_PVAR);
    int playerIndex;

    if (*(int *)(p + PV_ACTIVE_OWNER) != 0) return;
    for (playerIndex = 0; playerIndex < *g_vaMissionDefCount; ++playerIndex) {
        unsigned char *player = (unsigned char *)vaGetMissionDef_Metropolis(playerIndex);
        unsigned char *ownerObject;
        unsigned char *localMoby;
        int selector;
        int popupIndex;
        int mounted;
        unsigned char *globalOwner = *(unsigned char **)(g_matchTeamControlTable + 4);

        if (*(int *)(p + PV_GROUP_ROLE) != 0x539) continue;
        ownerObject = *(unsigned char **)(player + PLAYER_OWNER_OBJECT);
        if (ownerObject == 0 || *(int *)(player + PLAYER_BLOCK_FIELD) != 0) continue;
        if (metropolisRecoveredDirectCall_003e67d8(
                *(int *)(globalOwner + 0x38)) != 0) continue;

        selector = *(int *)(p + PV_TARGET_SELECTOR);
        if (selector != -1) {
            if (ownerObject == 0 ||
                *(int *)(*(unsigned char **)(ownerObject + 4) + 0x40) != selector) continue;
        }
        localMoby = *(unsigned char **)(player + PLAYER_LOCAL_MOBY);
        if (!(vecDistance3Squared_Metropolis(
                (const float *)(moby + MOBY_POSITION),
                (const float *)(localMoby + MOBY_POSITION)) < 9.0f)) continue;
        {
            float dz = *(float *)(moby + MOBY_POSITION + 8) -
                       *(float *)(localMoby + MOBY_POSITION + 8);
            if (dz < 0.0f) dz = -dz;
            if (!(dz < 5.0f)) continue;
        }
        if (effect109dDecodePlayerA5(player + PLAYER_MARKER_B) == 0x14) continue;
        mounted = *(void **)(player + PLAYER_LINK) != 0 &&
                  *(unsigned char *)(*(unsigned char **)(player + PLAYER_LINK) + LINK_MOUNTED) != 0 &&
                  effect109dDecodePlayerA5(player + PLAYER_MARKER_A) == 0x31;
        if (mounted) continue;

        if (!playerStateEventBitIsSet_Metropolis(player, 0x15)) {
            playerQueueStateEventNotification_Metropolis(player, 0x15);
        }
        popupIndex = *(int *)(player + PLAYER_INDEX);
        if (g_effectPositiveTargetingPopups[popupIndex].state == 4 ||
            g_effectPositiveTargetingPopups[popupIndex].state == 5) continue;
        g_effectPositiveTargetingPopups[popupIndex].state = 6;
        g_effectPositiveTargetingPopups[popupIndex].duration = 10;
        g_effectPositiveTargetingPopups[popupIndex].timer = 0;
        renderQueueScreenSpriteCallback_Metropolis(
            (void *)effectActorShowPositiveTargetingPopup_Metropolis, localMoby);

        if ((*(unsigned int *)(*(unsigned char **)(player + PLAYER_FLAGS_OBJECT) + 0x1A4) & 0x10) != 0) {
            int ownerHandle = *(int *)(*(unsigned char **)(ownerObject + 4) + 0x38);
            if (effect109dStartCooldownForOwnerHandle_Metropolis(ownerHandle)) {
                if (!playerStateEventBitIsSet_Metropolis(player, 0x10)) {
                    playerQueueStateEventNotification_Metropolis(player, 0x10);
                }
                vaSoundPlayByOClassFunc_Metropolis(10, 0, moby, 0x109D);
                p[PV_ATTACH_EVENT] = 1;
                metropolisRecoveredDirectCall_003e6880(
                    moby, *(int *)(player + PLAYER_UID));
                break;
            }
        }
    }

    if (p[PV_ATTACH_EVENT] != 0) {
        effectActorQueueType4PayloadEvent_Metropolis(actorUid, g_effectLocalClientId, moby);
        p[PV_ATTACH_EVENT] = 0;
    }
}
