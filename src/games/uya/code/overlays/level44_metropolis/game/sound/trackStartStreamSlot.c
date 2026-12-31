// shelf-compile-profile: g8_opt_stack_streamslot_ps2eeas_g8
// shelf-hoist-only: D_001D7D00

#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef unsigned short u16;

typedef struct { // 0x28
    /* 0x000 */ unsigned handle;
    /* 0x004 */ short track;
    /* 0x006 */ short volume;
    /* 0x008 */ short flags;
    /* 0x00a */ short state;
    /* 0x00c */ short requested;
    /* 0x00e */ short timer;
    /* 0x010 */ short pad;
    /* 0x014 */ int value;
    /* 0x018 */ int rate;
    /* 0x01c */ u8 *owner;
    /* 0x020 */ int index;
    /* 0x024 */ int remaining;
} Slot;

typedef struct { // 0x120
    /* 0x000 */ u8 prefix[192];
    /* 0x0c0 */ unsigned handle;
    /* 0x0c4 */ u8 *definition;
    /* 0x0c8 */ u16 kind;
    /* 0x0ca */ short field;
    /* 0x0cc */ short volume;
    /* 0x0ce */ short mode;
    /* 0x0d0 */ u8 flags;
    /* 0x0d1 */ u8 pad[3];
    /* 0x0d4 */ int word;
    /* 0x0d8 */ int pad1;
    /* 0x0dc */ u8 *owner;
    /* 0x0e0 */ float pos[4];
    /* 0x0f0 */ UyaQuadword velocity;
    /* 0x100 */ int time;
    /* 0x104 */ u8 pad2[20];
    /* 0x118 */ int options;
} Channel;

typedef struct { // 0x80
    /* 0x000 */ u8 bytes[128];
} Record;

extern Record D_001FE1A0[];
extern u8 D_001D7D00;
extern void trackTransitionLoadCallback_Metropolis(void);
extern void trackResolveResource_Metropolis(int, int *, int *);
extern void trackResolveLoadMode_Metropolis(int, int *);
extern int soundFindFreeHandleSlot_Metropolis(u8 *);
extern void func_194858(int, int, int, int, int, int, int, int, int, int, void (*)(void), unsigned long);

void trackStartStreamSlot_Metropolis(int track, int flags, u8 *owner, Slot *slot, int volume)
{
    int resource, offset, mode;
    int index, options;
    register int id __asm__("$17") = track;
    Channel *ch;
    register u8 *definition __asm__("$7");

    if (slot->handle)
        return;
    trackResolveResource_Metropolis(track, &resource, &offset);
    trackResolveLoadMode_Metropolis(id, &mode);
    if (!resource)
        return;

    index = soundFindFreeHandleSlot_Metropolis(owner);
    if (index == -1)
        return;

    slot->value = 10;
    slot->handle = 0xffffffffu;
    slot->rate = 48000;
    slot->state = 1;
    slot->remaining = 600;
    slot->track = id;
    slot->flags = flags;
    slot->volume = volume;
    slot->pad = 0;
    slot->owner = owner;
    slot->index = index;

    /* Channel fields start 192 bytes past the indexed 128-byte record. */
    ch = (Channel *)&D_001FE1A0[index];
    definition = &D_001D7D00;
    __asm__ ("" : "+r"(definition));
    ch->field = -1;
    ch->kind = ((u16 *)definition)[13];
    ch->volume = volume;
    ch->definition = definition;
    ch->owner = owner;
    ch->time = 0;
    clearQuadword((u8 *)D_001FE1A0 + 240 + index * 128);

    /* A positional stream follows the owner with a one-unit Z offset. */
    options = 0;
    if (owner) {
        *(UyaQuadword *)((u8 *)D_001FE1A0 + index * 128 + 224) = *(UyaQuadword *)(owner + 16);
        ch->pos[2] += 1.0f;
    } else {
        clearQuadword((u8 *)D_001FE1A0 + 224 + index * 128);
        options = 17;
    }

    __asm__ ("" : "+r"(index));
    ch = (Channel *)&D_001FE1A0[index];
    ch->handle = 0xffffffffu;
    ch->options = options;
    ch->flags = 8;
    ch->mode = 0;
    ch->word = 0;

    func_194858(resource, offset, 0, 0, slot->volume, 0, mode, 0, 0, 1,
        trackTransitionLoadCallback_Metropolis, (unsigned)slot);
}
