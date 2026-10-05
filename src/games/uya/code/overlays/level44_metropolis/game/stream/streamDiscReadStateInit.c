/* shelf-compile-profile: shared */
extern int D_001DA058;

struct StreamDiscState {
    int unk_00;
    int unk_04;
    int unk_08;
};

int streamDiscReadStateInit_Metropolis(struct StreamDiscState *state, int a1, int a2)
{
    D_001DA058 = 0;
    state->unk_08 = a1;
    state->unk_00 = a2;
    return 1;
}
