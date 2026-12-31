#ifndef UYA_METROPOLIS_PILOT_EFFECT_H
#define UYA_METROPOLIS_PILOT_EFFECT_H

typedef struct {
    char pad[32];
    float amplitude0;
    int unk24, duration0, timer;
    float amplitude1;
    int unk34, duration1, unk3C;
    float amplitude2;
    int unk44, duration2, unk4C;
    char rest[1120 - 80];
} PilotCamera;

extern PilotCamera g_playerCameraBlocks[];
extern void playerPlaySound_Metropolis(int sound, void *target);
extern void vaSoundMobyPlayFunc_Metropolis(int sound, int mode, void *moby);

/* The first seat reads its camera index again after each write.
 * All three channels reset the timer at offset 0x2C. */
#define PILOT_EFFECT(index, frames, a, b, c) do { \
    (g_playerCameraBlocks + (index))->amplitude0 = (a); \
    (g_playerCameraBlocks + (index))->duration0 = (frames); \
    (g_playerCameraBlocks + (index))->timer = 0; \
    (g_playerCameraBlocks + (index))->amplitude1 = (b); \
    (g_playerCameraBlocks + (index))->duration1 = (frames); \
    (g_playerCameraBlocks + (index))->timer = 0; \
    (g_playerCameraBlocks + (index))->amplitude2 = (c); \
    (g_playerCameraBlocks + (index))->duration2 = (frames); \
    (g_playerCameraBlocks + (index))->timer = 0; \
} while (0)

#endif
