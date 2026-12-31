typedef unsigned char u8;
extern short **D_00242B64;
extern int D_00242B68;
extern u8 *D_0024906C;
extern float vecDistance_Metropolis(const void *, const void *);

int terrainInstanceFindNearestFallbackAnyGroup_Metropolis(u8 *moby, int group)
{
    int best = -1;

    /* Bit 15 marks the final entry, so test the preceding word on each advance. */
    if (group != -1) {
        float bestDist = 9999.0f;
        short *list = D_00242B64[group];
        while (list && (list[-1] >= 0 || list == D_00242B64[group])) {
            u8 *inst = D_0024906C + ((*list & 0x7fff) << 6);
            float distance;
            if (!inst)
                break;
            distance = vecDistance_Metropolis(inst + 48, moby + 16);
            if (distance < bestDist) {
                bestDist = distance;
                best = *list & 0x7fff;
            }
            ++list;
        }
    }

    /* Search across groups only when the preferred group had no match. */
    if (best == -1) {
        int i;
        float bestDist = 9999.0f;
        for (i = 0; i < D_00242B68; ++i) {
            short *list = D_00242B64[i];
            while (list && (list[-1] >= 0 || list == D_00242B64[i])) {
                u8 *inst = D_0024906C + ((*list & 0x7fff) << 6);
                float distance;
                if (!inst)
                    break;
                distance = vecDistance_Metropolis(inst + 48, moby + 16);
                if (distance < bestDist) {
                    bestDist = distance;
                    best = *list & 0x7fff;
                }
                ++list;
            }
        }
    }
    return best;
}
