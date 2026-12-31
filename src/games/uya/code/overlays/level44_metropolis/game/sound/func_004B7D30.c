// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8

struct SoundEntry {
    int id, value;
};
struct SoundSelection {
    short id, index;
    int value;
};
extern struct SoundEntry D_003BC380[];

void func_004B7D30(struct SoundSelection *selection)
{
    int i;

    /* The sentinel also supplies the fallback value. */
    for (i = 0; D_003BC380[i].id != -1; ++i) {
        if (D_003BC380[i].id == selection->id)
            break;
    }
    selection->index = i;
    selection->value = D_003BC380[i].value;
}
