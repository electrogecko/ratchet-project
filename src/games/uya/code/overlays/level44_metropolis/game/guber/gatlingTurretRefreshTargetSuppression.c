// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct {
    char pad[544];
    unsigned uid;
    char gap[124];
    int suppressed;
} State;

typedef struct {
    char pad[32];
    unsigned char mode;
    char gap[71];
    State *state;
} Moby;

typedef struct {
    char pad[3];
    unsigned char type;
    char gap[724];
    void *driver, *passenger;
} Target;

extern void gatlingTurretClearTargetSuppression_Metropolis(Moby *);
extern Target *vaGuberGetObjectByUID_Metropolis(unsigned);
extern int playerIsActiveOrRecentlyUpdated_Metropolis(void *);
extern void mobySetStateAndRememberPrevious_Metropolis(Moby *, int, int);

void gatlingTurretRefreshTargetSuppression_Metropolis(Moby *moby)
{
    State *state = moby->state;
    unsigned int active;
    Target *target;

    if (state->uid == 0xffffffff) {
        gatlingTurretClearTargetSuppression_Metropolis(moby);
        return;
    }

    active = 1;
    target = vaGuberGetObjectByUID_Metropolis(state->uid);
    if (target) {
        int type = target->type & 15;
        if (type) {
            if (type == 3 && (target->driver || target->passenger)) {
                int first = playerIsActiveOrRecentlyUpdated_Metropolis(target->driver);
                int second = playerIsActiveOrRecentlyUpdated_Metropolis(target->passenger);
                {
                    int result = first || second;
                    active = result;
                }
            }
        } else {
            active = playerIsActiveOrRecentlyUpdated_Metropolis(target);
        }
    }

    if (!active) {
        if (!state->suppressed) {
            state->suppressed = 1;
            if (moby->mode == 2 || moby->mode == 3)
                mobySetStateAndRememberPrevious_Metropolis(moby, 4, -1);
        }
    } else if (state->suppressed) {
        gatlingTurretClearTargetSuppression_Metropolis(moby);
    }
}
