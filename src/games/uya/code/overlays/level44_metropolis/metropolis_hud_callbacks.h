#ifndef METROPOLIS_HUD_CALLBACKS_H
#define METROPOLIS_HUD_CALLBACKS_H

typedef int (*Callback)(void);

typedef struct {
    Callback update;
    Callback render;
} HudCallbackPair;

typedef struct {
    unsigned char pad[0x24d9c];
    void (*render)(void);
    void (*update)(void);
    unsigned char gap[20];
    HudCallbackPair first;
    HudCallbackPair group[4];
    HudCallbackPair extra[3];
} Hud;

extern Hud *D_00242BD0;
extern int D_00248398;

/* The indirect call adds the array offset after forming the indexed base. */
#define HUD_PAIR(field, i) \
    ((HudCallbackPair *)((i) * sizeof(HudCallbackPair) + (unsigned int)D_00242BD0 + \
                       (unsigned int)&((Hud *)0)->field))

#endif
