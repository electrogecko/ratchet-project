// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned char u8;
typedef int (*DamageCheck)(u8 *, int);

extern u8 *vaMobyGetDamageFunc_Metropolis(u8 *, int, int);
extern float mobyEffectQueryStateValue_Metropolis(u8 *, u8 *);
extern u8 *vaGetDamager_Metropolis(u8 *);
extern void vaSoundMobyPlayFunc_Metropolis(int, int, u8 *);
extern void memFill32_Metropolis(void *, int, int);
extern float teamDamageObjectiveReadPendingDamageEvent_Metropolis(u8 *, u8 *);
extern void mobyStartColorPulse_Metropolis(u8 *, u8 *);
extern void mobySetStateAndRememberPrevious_Metropolis(u8 *, int, int);
extern int teamDamageObjectiveHasQueuedDestroyedEvent_Metropolis(u8 *);
extern void teamDamageObjectiveQueueDestroyedEvent_Metropolis(u8 *, u8 *);
extern void teamDamageObjectiveQueueDamageEvent_Metropolis(float, u8 *, const void *);

int teamDamageObjectiveDamageCallback_Metropolis(u8 *obj, int skip)
{
    register u8 *state __asm__("$19") = *(u8 **)(obj + 104);
    u8 *damage;
    u8 *attacker;
    u8 *player;
    u8 credit[8];
    register u8 *buf __asm__("$4");
    float amount;
    float pending;
    float health;
    u8 allowed;

    if (skip) return 0;
    if (*(int *)(state + 128)) return 0;

    damage = vaMobyGetDamageFunc_Metropolis(obj, 0x10000, 0);
    amount = mobyEffectQueryStateValue_Metropolis(obj, damage);
    if (!damage || !*(u8 **)(damage + 32)) goto done;

    player = 0;
    attacker = vaGetDamager_Metropolis(*(u8 **)(damage + 32));
    allowed = 1;
    if (attacker) {
        DamageCheck check = *(DamageCheck *)(*(u8 **)(attacker + 20) + 28);
        allowed = check(attacker, *(int *)(state + 136)) ^ 1;
    }
    if (!allowed) goto done;

    vaSoundMobyPlayFunc_Metropolis(2, 0, obj);
    buf = credit;
    if (attacker) {
        u8 kind = attacker[3];

        /* Materialize the candidate before testing the object type. */
        player = attacker;
        __asm__ ("" : "+r"(player));
        if (kind & 15) player = 0;
    }

    memFill32_Metropolis(buf, 0, 8);
    pending = teamDamageObjectiveReadPendingDamageEvent_Metropolis(obj, credit);
    mobyStartColorPulse_Metropolis(obj, state + 112);
    if (player) credit[*(int *)(player + 9540)] += (int)amount;

    amount += pending;
    if (*(u8 **)(damage + 32)) {
        health = *(float *)(state + 48) - amount;
        health = health > 0.0f ? health : 0.0f;
        if (health == 0.0f) {
            mobySetStateAndRememberPrevious_Metropolis(obj, 2, -1);
            if (!teamDamageObjectiveHasQueuedDestroyedEvent_Metropolis(obj))
                teamDamageObjectiveQueueDestroyedEvent_Metropolis(obj, credit);
        } else {
            teamDamageObjectiveQueueDamageEvent_Metropolis(amount, obj, credit);
        }
    }

done:
    {
        register int value __asm__("$2") = 255;
        obj[168] = value;
    }
    return 0;
}
