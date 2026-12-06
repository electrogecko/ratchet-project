/* shelf-compile-profile: opt_stack_nosplit */
typedef unsigned char u8;
extern short **D_00242B64[];
extern u8 *D_0024906C[];
extern float vecDistance_Metropolis(u8 *, u8 *);
int terrainInstanceFindNearestInGroup_Metropolis(u8 *moby, int group) {
    int best = -1;
    if (group != -1) {
        float bestDist = 9999.0f;
        short *list = D_00242B64[0][group];
        while (list != 0 && (list[-1] >= 0 || list == D_00242B64[0][group])) {
            u8 *inst = D_0024906C[0] + ((*list & 0x7FFF) << 6);
            float d;
            if (inst == 0) break;
            d = vecDistance_Metropolis(inst + 0x30, moby + 0x10);
            if (d < bestDist) {
                bestDist = d;
                best = *list & 0x7FFF;
            }
            list++;
        }
    }
    return best;
}
