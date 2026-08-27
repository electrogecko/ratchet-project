/* 109d group player-state latch and target-height upkeep
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 { float x, y, z, w; } Vec4;

extern unsigned char vaPlayerObfuscateAddr_Metropolis[]; /* store A base, 0x3b6fe0 */

#define MOBY_PVAR             0x0068
#define PLAYER_VALUE_2A8      0x02A8
#define PLAYER_VALUE_14B8     0x14B8
#define PLAYER_MARKER_A       0x19E4
#define PLAYER_MARKER_B       0x19E6
#define PLAYER_LOCAL_MOBY     0x2524
#define MOBY_POSITION         0x0010

#define GROUP_OWNER_PLAYER    0x0008
#define GROUP_PLAYER_LATCH    0x000C
#define GROUP_LATCH_POSITION  0x0050
#define GROUP_EXIT_POSITION   0x0060
#define GROUP_TARGET_HEIGHT   0x007C

static unsigned int effectGroupDecodePlayerA5(const unsigned char *field)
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

/* effect109dGroupUpdatePlayerStateLatch  432 bytes / 108 instructions
 * contract : (void *groupMoby) -> int
 * confidence: high
 * matchable: unlikely -- two separately emitted forty-step obfuscated-state decodes
 * risks    : player `+0x14b8` retains a structural name
 *
 * State A value seven plus player scalar `+0x14b8 > 6` captures the local moby's position once.
 * The latch stays set while state remains seven. On exit it captures a second position, clears the
 * latch, and returns true only when vertical displacement from the first capture is strictly above
 * six. Entering and exit checks each decode the obfuscated state independently.
 */
int effect109dGroupUpdatePlayerStateLatch_Metropolis(void *mobyPtr)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *p = *(unsigned char **)(moby + MOBY_PVAR);
    unsigned char *player = *(unsigned char **)(p + GROUP_OWNER_PLAYER);
    int latch = *(int *)(p + GROUP_PLAYER_LATCH);

    if (effectGroupDecodePlayerA5(player + PLAYER_MARKER_A) == 7 &&
        *(float *)(player + PLAYER_VALUE_14B8) > 6.0f && latch == 0) {
        unsigned char *playerMoby = *(unsigned char **)(player + PLAYER_LOCAL_MOBY);
        *(int *)(p + GROUP_PLAYER_LATCH) = 1;
        *(Vec4 *)(p + GROUP_LATCH_POSITION) = *(Vec4 *)(playerMoby + MOBY_POSITION);
        latch = 1;
    }
    if (latch == 0) return 0;
    if (effectGroupDecodePlayerA5(player + PLAYER_MARKER_A) != 7) {
        unsigned char *playerMoby = *(unsigned char **)(player + PLAYER_LOCAL_MOBY);
        *(int *)(p + GROUP_PLAYER_LATCH) = 0;
        *(Vec4 *)(p + GROUP_EXIT_POSITION) = *(Vec4 *)(playerMoby + MOBY_POSITION);
        return *(float *)(p + GROUP_EXIT_POSITION + 8) -
               *(float *)(p + GROUP_LATCH_POSITION + 8) > 6.0f;
    }
    return 0;
}

/* effect109dGroupUpdateTargetHeight  428 bytes / 107 instructions
 * contract : (void *groupMoby) -> void
 * confidence: high
 * matchable: unlikely -- two full obfuscated-state decodes and branch-likely stores
 * risks    : player `+0x2a8` and `+0x14b8` retain structural names
 *
 * Secondary state four enables a special height source unless primary state is `0x83`. When the
 * player scalar is at most 6.5, `player+0x2a8` replaces target height only if it differs by at
 * least 0.5 and is no more than ten below the old target. Every other path uses local-moby Z.
 */
void effect109dGroupUpdateTargetHeight_Metropolis(void *mobyPtr)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *p = *(unsigned char **)(moby + MOBY_PVAR);
    unsigned char *player = *(unsigned char **)(p + GROUP_OWNER_PLAYER);
    unsigned char *playerMoby = *(unsigned char **)(player + PLAYER_LOCAL_MOBY);

    if (effectGroupDecodePlayerA5(player + PLAYER_MARKER_B) == 4 &&
        effectGroupDecodePlayerA5(player + PLAYER_MARKER_A) != 0x83 &&
        *(float *)(player + PLAYER_VALUE_14B8) <= 6.5f) {
        float candidate = *(float *)(player + PLAYER_VALUE_2A8);
        float old = *(float *)(p + GROUP_TARGET_HEIGHT);
        float delta = candidate - old;
        if (delta < 0.0f) delta = -delta;
        if (delta < 0.5f) return;
        if (old - candidate <= 10.0f) {
            *(float *)(p + GROUP_TARGET_HEIGHT) = candidate;
            return;
        }
    }
    *(float *)(p + GROUP_TARGET_HEIGHT) = *(float *)(playerMoby + MOBY_POSITION + 8);
}
