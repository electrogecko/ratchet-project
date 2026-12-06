/* shelf-compile-profile: g8_opt_stack */
#include "uya_overlay_types.h"

typedef unsigned char u8;

typedef struct {
    u8 pad0[170];
    short oclass;
} Linked1a1bMoby;

typedef struct {
    u8 pad0[28];
    Linked1a1bMoby *linked;
    u8 pad20[49 - 32];
    u8 active;
} Effect1a91ChildMoby;

typedef struct {
    u8 pad0[784];
    Linked1a1bMoby *expected[6];
    Effect1a91ChildMoby *children[6];
    u8 pad340[1128 - 832];
    int count;
} Effect1a91PVar;

typedef struct {
    u8 pad0[104];
    Effect1a91PVar *pVar;
} Effect1a91Moby;

int effect1a91FindInvalidLinked1a1bSlot_Metropolis(Effect1a91Moby *m) {
    Effect1a91PVar *p = m->pVar;
    int i;
    for (i = 0; i < p->count; i++) {
        Effect1a91ChildMoby *c = p->children[i];
        if (c == 0 || c->active == 0 || c->linked == 0 || c->linked->oclass != 6683 || c->linked != p->expected[i]) {
            return i;
        }
    }
    return -1;
}
