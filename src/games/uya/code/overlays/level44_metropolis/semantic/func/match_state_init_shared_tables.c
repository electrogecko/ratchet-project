/* Shared match-state and team/config table initialization.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"
#include <string.h>

extern unsigned char g_matchStateGlobals[]; /* 0x34f2e0 */
extern unsigned char g_matchForwardingActive; /* 0x1a5f08 */
extern int g_matchAuxiliaryFlag;              /* 0x249620 */
extern int g_levelId_Metropolis;              /* 0x24145c */

#define MSI_I16(base, offset) \
    (*(short *)((unsigned char *)(base) + (offset)))
#define MSI_I32(base, offset) \
    (*(int *)((unsigned char *)(base) + (offset)))
#define MSI_U8(base, offset) \
    (*(unsigned char *)((unsigned char *)(base) + (offset)))
#define MSI_PTR(base, offset) \
    (*(unsigned char **)((unsigned char *)(base) + (offset)))

/* matchStateInitSharedTables_Metropolis  198 instructions
 * contract : reset global match runtime state, bind the three shared tables,
 *            seed team slots, and derive the minimum live config count
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : three caller-owned table layouts and their slot indices are trusted;
 *            the 0x120-byte global subtable reset is intentionally opaque
 */
void matchStateInitSharedTables_Metropolis(
    int gameDataValue, void *teamControlTable,
    void *scoreTable, void *matchConfigTable)
{
    unsigned char *state = g_matchStateGlobals;
    unsigned char *team = (unsigned char *)teamControlTable;
    unsigned char *config = (unsigned char *)matchConfigTable;
    int count;
    int i;

    MSI_I32(state, 0x000) = gameDataValue;
    MSI_I32(state, 0x010) = -1;
    MSI_I32(state, 0x004) = -1;
    MSI_I32(state, 0x1A8) = 0;
    MSI_I32(state, 0x1E8) = 0;
    MSI_I32(state, 0x1EC) = 0;
    MSI_I32(state, 0x00C) = 0;
    MSI_I32(state, 0x014) = 0;
    MSI_I32(state, 0x1F0) = 0;
    MSI_I32(state, 0x1F4) = 0;
    g_matchAuxiliaryFlag = 0;

    MSI_I32(state, 0x1E0) = 0;
    MSI_I32(state, 0x1CC) = 0;
    MSI_I32(state, 0x1B8) = 0;

    MSI_I32(state, 0x1F4) = 0;
    for (i = 0; i < 8; ++i) {
        if (MSI_I32(team, 0x60 + i * 4) != -1)
            MSI_I32(state, 0x1F4)++;
    }
    MSI_I32(state, 0x1FC) = 0;
    MSI_I32(state, 0x1F8) = 0;

    for (i = 0; i < 8; ++i) {
        MSI_I16(state, 0x018 + i * 4) = 0;
        MSI_I16(state, 0x01A + i * 4) = 0;
        MSI_I32(state, 0x058 + i * 4) = 0;
        MSI_U8(state, 0x038 + i) = 0;
        MSI_U8(state, 0x040 + i) = 0;
        MSI_U8(state, 0x048 + i) = 0;
        MSI_U8(state, 0x050 + i) = 0;
        MSI_I16(state, 0x198 + i * 2) = 0;
    }
    g_matchForwardingActive = 0;
    MSI_I32(state, 0x200) = 0;
    MSI_I32(state, 0x204) = 0;
    MSI_I32(state, 0x208) = 0;
    memset(state + 0x078, 0, 0x120);

    MSI_PTR(state, 0x20C) = team;
    MSI_PTR(state, 0x210) = (unsigned char *)scoreTable;
    MSI_PTR(state, 0x214) = config;

    for (i = 0; i < 8; ++i) {
        MSI_I32(team, 0x088 + i * 4) = 6;
        MSI_I32(team, 0x0A8 + i * 4) = -1;
        MSI_I32(team, 0x0E8 + i * 4) = 100;
        if (MSI_I32(team, 0x040 + i * 4) != -1)
            MSI_I32(team, 0x168)++;
    }

    i = MSI_I32(team, 0x080);
    MSI_I32(team, 0x088 + i * 4) = 0;
    MSI_I32(team, 0x0C8 + i * 4) = 0;
    MSI_I32(team, 0x0E8 + i * 4) = 100;
    i = MSI_I32(team, 0x084);
    MSI_I32(team, 0x088 + i * 4) = 1;
    MSI_I32(team, 0x0C8 + i * 4) = 1;
    MSI_I32(team, 0x0E8 + i * 4) = 100;

    MSI_I32(config, 0x104) = 0;
    if (MSI_I32(config, 0x108) < 9) {
        count = 0;
        for (i = 0; i < 64; ++i) {
            if (MSI_I32(config, i * 4) != -1)
                ++count;
        }
        i = 8;
        if ((unsigned int)(g_levelId_Metropolis - 46) < 4u)
            i = 4;
        count = (int)((float)count * 0.33f);
        if (count < i)
            count = i;
        MSI_I32(config, 0x108) = count;
    }
}
