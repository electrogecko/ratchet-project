// shelf-compile-profile: g8_opt_stack_ps2eeas

typedef struct {
    int reserved;
    int selected;
    int unknown;
    int count;
    unsigned char pad[0xC];
    int direction;
    unsigned char fields[0x34];
    float distance;
    float delta;
} Menu;

void uiCommitPreloadedImageMenuScrollDelta_Metropolis(Menu *menu)
{
    if (menu->delta > menu->distance || menu->delta < -menu->distance) {
        int selected, clamped;

        if (menu->direction == 1 || menu->direction == 3)
            selected = ++menu->selected;
        else
            selected = --menu->selected;

        clamped = selected < 0 ? 0 : selected;
        menu->selected = clamped >= menu->count ? menu->count - 1 : clamped;
        menu->direction = 0;
        menu->delta = 0.0f;
    }
}
