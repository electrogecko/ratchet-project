// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef int (*Callback)(void *);
typedef struct { int pad; Callback *vt; } Provider;
typedef struct { int pad[8]; Provider *slots[12]; } State;
typedef struct { int pad; State *state; } Engine;

void uiEngineBroadcastProviderCallbacks_Metropolis(Engine *e)
{
    int i;
    for (i = 0; i < 12; ++i) {
        Provider *p = e->state->slots[i];
        if (p) p->vt[4](p);
    }
}
