// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
// shelf-hoist-only: D_1D7978

typedef struct {
    unsigned char pad[328];
    int slot;
    unsigned char pad14c[16];
    int mode, reserved, operation, pendingSlot;
    int unknown[2];
    void *buffer;
    int field178;
    int dirty;
} SaveState;

extern SaveState D_1A4560;
extern int D_2404A0, D_1D7978;
extern unsigned char D_21E3E0[];
extern void func_139328(void *);
extern void func_192508(void *);
struct SaveChunk;
extern unsigned saveBufferBuildFromChunkList_Metropolis(unsigned char *, int, const struct SaveChunk *);

int saveBufferStartDirtyWriteIfNeeded_Metropolis(void)
{
    SaveState *state;

    func_139328(&D_2404A0);
    func_192508(&D_2404A0);
    state = &D_1A4560;
    if (state->slot == -1)
        return 0;
    if (state->dirty && state->mode < 3 && state->operation < 0) {
        register int operation __asm__("$3");

        state->buffer = D_21E3E0;
        saveBufferBuildFromChunkList_Metropolis(state->buffer, 0, (const struct SaveChunk *)&D_1D7978);
        /* Only schedule a write if the builder left the slot idle. */
        operation = state->operation;
        if (operation < 0) {
            state->operation = 34;
            state->pendingSlot = state->slot;
        }
    }
    return D_1A4560.operation == 34;
}
