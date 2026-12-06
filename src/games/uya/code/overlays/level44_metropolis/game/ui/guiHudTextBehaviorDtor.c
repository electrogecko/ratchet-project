/* shelf-compile-profile: opt_stack_nosplit */
typedef unsigned char u8;
typedef struct {
    u8 pad[0x24];
    void *f24;
} HudTextBehavior;

extern void *D_002453C0;
void guiAnimBehaviorDtor_Metropolis(void *);

void guiHudTextBehaviorDtor_Metropolis(HudTextBehavior *a0) {
    a0->f24 = &D_002453C0;
    guiAnimBehaviorDtor_Metropolis(a0);
}
