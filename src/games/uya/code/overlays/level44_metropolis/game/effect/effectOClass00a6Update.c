// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DB010 D_001DB014

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef struct {
    int unused, timer, hits, cooldown;
    int indices[4];
    u8 *children[4];
} State;
extern u8 *D_002485DC;
extern int D_001DB010, D_001DB014;
extern void *vaMobyGetDamageFunc_Metropolis(u8 *, int, int);
extern int vaFastDecTimeInt_Metropolis(int *);
extern void vaMobyDeleteFunc_Metropolis(u8 *);

void effectOClass00a6Update_Metropolis(u8 *obj)
{
    State *s = *(State **)(obj + 104);
    void *damage;
    int i;

    switch (obj[32]) {
    case 0:
        obj[32] = 1;
        s->timer = D_001DB010;
        s->hits = 3;
        s->children[0] = D_002485DC + (s->indices[0] << 8);
        s->children[1] = D_002485DC + (s->indices[1] << 8);
        s->children[2] = D_002485DC + (s->indices[2] << 8);
        s->children[3] = D_002485DC + (s->indices[3] << 8);
        break;
    case 1:
        damage = vaMobyGetDamageFunc_Metropolis(obj, 0x10000, 0);
        vaFastDecTimeInt_Metropolis(&s->cooldown);
        if (damage && !s->cooldown) {
            obj[168] = 255;
            s->cooldown = D_001DB014;
            if (--s->hits <= 0) {
                vaMobyDeleteFunc_Metropolis(obj);
                return;
            }
        }

        if (s->children[0][32] == 80 || s->children[1][32] == 80 ||
            s->children[2][32] == 80 || s->children[3][32] == 80) {
            if (vaFastDecTimeInt_Metropolis(&s->timer)) {
                s->timer = D_001DB010;
                /* One eligible child per expired timer. */
                for (i = 0; i < 4; i++) {
                    if (s->children[i][32] == 80) {
                        s->children[i][32] = 81;
                        *(UyaQuadword *)(s->children[i] + 16) = *(UyaQuadword *)(obj + 16);
                        s->children[i][168] = 255;
                        break;
                    }
                }
            }
        }
        break;
    }
}
