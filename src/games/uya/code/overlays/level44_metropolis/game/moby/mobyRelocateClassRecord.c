// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef struct {
    int first, tag, second, unused;
} Sprite;
typedef struct {
    u8 ids[12];
    unsigned data;
} Remap;
typedef struct {
    u8 pad[16], count, unused[3];
    int extra, other, offsets[1];
} Part;
typedef struct {
    Sprite *sprites;
    u8 a, b, c, pad, flags, reserved[2], pages, parts, align[3];
    int x, y, z;
    int *links;
    Remap *remaps;
    int other, aux;
    u8 extra, space[26], state;
    Part *list[1];
} Class;
typedef struct {
    char pad[10];
    signed short palette;
    int other;
} Texture;
typedef struct {
    char pad[32];
    int base;
} Memory;
extern Memory D_001FC5D0;
extern unsigned long D_00264D00[][3];
extern u8 D_0026E850[];
extern UyaQuadword D_00271A70[];
extern void levelLoadBuildSpritePackets_Metropolis(void *, void *, const unsigned char *, int);

void mobyRelocateClassRecord_Metropolis(Class *c, Texture *table, u8 *ids, int slot)
{
    int count = c->a + c->b + c->c;
    int i, j, l;

    if (c->extra)
        count += ((u8 *)((int)c + (c->extra << 4)))[1];
    if (c->sprites) {
        Sprite *p = c->sprites = (Sprite *)((int)c + (int)c->sprites);
        for (i = 0; i < count; i++, p++) {
            p->first += (int)c;
            p->second += (int)c;
        }
    }
    if (c->x)
        c->x = (int)c + c->x;
    if (c->y)
        c->y = (int)c + c->y;
    if (c->z)
        c->z = (int)c + c->z;
    if (c->links) {
        int n;
        c->links = (int *)((int)c + (int)c->links);
        n = c->links[0];
        for (i = 0; i < n; i++)
            c->links[i + 1] += (int)c;
    }

    /* The last relocated data offset carries the high bit. Each list of
     * texture indices has its own byte terminator. */
    if (c->remaps) {
        Remap *r = c->remaps = (Remap *)((int)c + (int)c->remaps);
        do {
            u8 *id = r->ids;
            r->data += (int)c;
            while (*id != 255) {
                *id = ids[*id];
                id++;
            }
            if ((int)r->data < 0)
                break;
            r++;
        } while (1);
    }

    if (c->pages) {
        int n = c->pages >> 4;
        short *dst = (short *)((char *)c->remaps - ((c->pages & 15) * n << 10) - 16);
        for (l = 0; l < n; l++) {
            if (table) {
                int index = table[ids[l]].palette;
                index += D_001FC5D0.base >> 8;
                dst[l] = index;
            } else {
                dst[l] = (D_00264D00[ids[l]][0] >> 37) & 0x3fff;
            }
        }
    }

    if (c->aux)
        c->aux = (int)c + c->aux;
    for (i = 0; i < c->parts; i++) {
        if (c->list[i]) {
            Part *part = c->list[i] = (Part *)((int)c + (int)c->list[i]);
            if (!c->flags && part->count > 1)
                part->count = 1;
            if (part->extra)
                part->extra = (int)part + part->extra;
            for (j = 0; j < part->count; j++)
                part->offsets[j] = (int)c + part->offsets[j];
        }
    }

    if (slot >= 0)
        D_00271A70[D_0026E850[slot]] = *(UyaQuadword *)ids;
    if (c->sprites)
        levelLoadBuildSpritePackets_Metropolis(c->sprites, table, ids, count);
    if (c->state == 255)
        c->state = 0;
}
