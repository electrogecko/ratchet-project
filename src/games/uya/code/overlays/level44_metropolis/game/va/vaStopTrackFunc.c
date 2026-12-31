// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
// shelf-hoist-only: D_001D7CF8 D_001DCF70

typedef struct {
    int handle;
    short track, volume, flags, state;
    int reserved[7];
} Slot;

typedef struct {
    int pad[11];
    short field2c, pad2e;
    int pad30[3];
    short current, next;
    int pad40;
    Slot slots[4];
} TrackState;

extern TrackState D_002257E0;
extern int D_001D7CF8, D_001DCF70, D_00248800;
extern void func_194760(void);
extern void func_194820(void);
extern int func_193680(void);
extern void func_139E08(int);
extern void func_194A38(int);

void vaStopTrackFunc_Metropolis(void)
{
    TrackState *s;

    D_001D7CF8 = 1;
    D_001DCF70 = 180;
    func_194760();
    func_194820();

    while (func_193680()) {
        func_139E08(0);
        if (!D_00248800)
            break;
        D_00248800--;
    }
    func_194A38(1);

    s = &D_002257E0;
    s->slots[0].state = 0;
    s->slots[0].flags = 0;
    s->slots[0].handle = 0;
    /* Preserve a selected track in the first slot before clearing the IDs. */
    if (s->current != -1)
        s->slots[0].track = s->current;

    s->slots[1].state = 0;
    s->slots[1].flags = 0;
    s->slots[1].handle = 0;
    s->slots[2].state = 0;
    s->slots[2].flags = 0;
    s->slots[2].handle = 0;
    s->slots[3].state = 0;
    s->slots[3].flags = 0;
    s->slots[3].handle = 0;
    s->field2c = 0;
    s->current = -1;
    s->next = -1;
    D_001D7CF8 = 0;
}
