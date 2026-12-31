// shelf-compile-profile: g32_opt_stack_ps2eeas_g32

typedef struct {
    char pad[9544];
    int team;
} Player;

typedef struct {
    char pad[36];
    struct { char pad[16]; void *target; } *cls;
    char gap[112];
    void *target;
} Moby;

extern Player *vaPlayerStructArray_Metropolis[8];
extern Moby *g_mode8HoloshieldPlayerSlots_Metropolis[8][4];


void mode8RestoreTeamMobyTargets_Metropolis(int team)
{
    int i;

    for (i = 0; i < 8; i++) {
        if (!vaPlayerStructArray_Metropolis[i] ||
            vaPlayerStructArray_Metropolis[i]->team != team) {
            Moby **list = g_mode8HoloshieldPlayerSlots_Metropolis[i];
            int j = 3;

            do {
                Moby *obj = *list;
                j--;
                if (obj)
                    obj->target = obj->cls->target;
                /* Keep the slot pointer live until the optional restore completes. */
                __asm__ ("" : : "r"(list));
                list++;
            } while (j >= 0);
        }
    }
}
