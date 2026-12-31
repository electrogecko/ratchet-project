// shelf-compile-profile: g32_opt_stack_ps2eeas_g32

typedef struct {
    int pad[131];
    int *settings;
} MatchState;

extern MatchState D_0034F2E0;
extern unsigned char *vaPlayerStructArray_Metropolis[8];
extern unsigned char *D_002485DC;
extern float vecDistanceSquared_Metropolis(const float *a, const float *b);

int uiRadarHasNearbyFriendlyTarget_Metropolis(const float *position, int team, int friendly)
{
    int found = team == friendly;
    int i, j;

    if (!found) {
        for (i = 0; i < 8; i++) {
            unsigned char *player = vaPlayerStructArray_Metropolis[i];

            if (!player)
                continue;
            if (*(int *)(player + 9544) != friendly)
                continue;
            if (vecDistanceSquared_Metropolis((float *)(player + 160), position) < 1225.0f) {
                found = 1;
                break;
            }
        }

        /* Retail checks these slots even after a player hit. */
        for (j = 0; j < 8; j++) {
            register int *settings __asm__("$4") = D_0034F2E0.settings;
            register int offset __asm__("$3");
            register int *slot __asm__("$2");
            register int other __asm__("$3");
            register int index __asm__("$5");

            /* Keep the settings load and slot calculation in separate EE registers. */
            __asm__ ("" : "+r"(settings));
            offset = j * 4;
            slot = (int *)((unsigned char *)settings + offset);
            __asm__ ("" : "+r"(slot));
            index = slot[24];

            if (index < 0)
                continue;
            other = slot[42];
            if (other != friendly)
                continue;
            if (vecDistanceSquared_Metropolis((float *)(D_002485DC + index * 256 + 16), position) < 2500.0f) {
                found = 1;
                break;
            }
        }
    }
    return found;
}
