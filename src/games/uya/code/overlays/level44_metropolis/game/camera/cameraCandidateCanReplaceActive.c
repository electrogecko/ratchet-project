// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned char u8;
typedef int (*Check)(u8 *, u8 *);
typedef struct {
    int pad;
    Check check;
    int rest[3];
} Mode;
extern Mode D_003BC280[];
extern u8 D_0024A040[][1120], D_0024A190[][1120];
extern u8 *g_cameraTargetModeTable;
extern int spawnPointTransformLocalVector_Metropolis(void *, void *, int);

int cameraCandidateCanReplaceActive_Metropolis(int player, u8 *candidate, u8 *current)
{
    u8 *rule = candidate + 116;
    Check check;

    if (!candidate[124])
        return 0;
    check = D_003BC280[*(short *)(candidate + 140)].check;
    if (check) {
        int result = check(candidate, current);
        if (result == -1)
            return 0;
        if (result == 1)
            return 1;
    }

    switch (*(int *)rule) {
        case 1:
        case 2:
            if (!rule[9])
                return 0;
            /* Fall through to the normal priority check. */
        case 0:
            if (!current || *(short *)(current + 126) || rule[8] > current[124])
                return 1;
            break;
        case 4: {
            u8 *volume = *(u8 **)(g_cameraTargetModeTable + *(short *)(candidate + 132) * 32 + 28);
            if (!current || *(short *)(current + 126) || rule[8] > current[124]) {
                u8 *anchor = D_0024A190[player];
                if (spawnPointTransformLocalVector_Metropolis(anchor + 64, *(void **)(volume + 12), 0))
                    return 1;
            }
            break;
        }
        case 7: {
            u8 *slot = D_0024A040[player];
            int mode = *(short *)(candidate + 134);
            if (mode == *(int *)(slot + 588) &&
                (*(short *)(current + 126) || rule[8] > current[124]))
                return mode != 3;
            break;
        }
    }
    return 0;
}
