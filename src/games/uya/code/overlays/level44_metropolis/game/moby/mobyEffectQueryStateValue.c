// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned char u8;
typedef struct {
    int pad;
    short health;
    u8 reserved[17], kind;
    u8 *source;
    short age;
} State;
typedef struct {
    u8 pad[32];
    u8 *source;
    unsigned int flags;
    u8 type;
    float amount;
} Hit;

extern State *mobyGetPVarStateObject_Metropolis(char *);
extern int mobyResolveDamageSourceKind_Metropolis(u8 *);
extern int mobyGetLinkedStateObjectValue_Metropolis(char *);

float mobyEffectQueryStateValue_Metropolis(char *obj, Hit *hit)
{
    State *state = mobyGetPVarStateObject_Metropolis(obj);
    float amount = 0;

    if (!state)
        return amount;
    if (state->source) {
        if (state->source[32] == 254) goto clear;
        if (state->source[32] != 253) goto advance;
clear:
        state->age = 0;
        state->source = 0;
    }
advance:
    if (state->age && state->age++ > 120) {
        state->source = 0;
        state->age = 0;
    }

    if (hit) {
        amount = hit->amount;
        if (hit->source) {
            if (state->source != hit->source) {
                state->source = hit->source;
                state->kind = mobyResolveDamageSourceKind_Metropolis(hit->source);
                state->age = 1;
            } else if (hit->type == 9) {
                /* Type 9 retains its age through suppressed hits. */
                if (state->age < 60)
                    amount = 0;
                else
                    state->age = 1;
            } else {
                if (state->age < 10)
                    amount = 0;
                state->age = 1;
            }
        }
        if (state->health <= 1.0f && amount > 0 && amount < 1)
            amount = 1;

        if (hit->flags & 0x100000) {
            u8 *linked = (u8 *)mobyGetLinkedStateObjectValue_Metropolis(obj);
            if (linked)
                linked[24] = 1;
        } else if (hit->flags & 0x200000) {
            u8 *linked = (u8 *)mobyGetLinkedStateObjectValue_Metropolis(obj);
            if (linked)
                linked[24] = 2;
        } else if (hit->flags & 0x400000) {
            u8 *linked = (u8 *)mobyGetLinkedStateObjectValue_Metropolis(obj);
            if (linked)
                linked[24] = 3;
        } else if (hit->flags & 0x10000000) {
            u8 *linked = (u8 *)mobyGetLinkedStateObjectValue_Metropolis(obj);
            if (linked)
                linked[24] = 4;
        } else {
            u8 *linked = (u8 *)mobyGetLinkedStateObjectValue_Metropolis(obj);
            if (linked)
                linked[24] = 0;
        }
    }
    return amount;
}
