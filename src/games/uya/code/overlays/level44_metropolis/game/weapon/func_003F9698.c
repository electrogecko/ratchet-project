// shelf-compile-profile: g8_opt_stack_ps2eeas

extern unsigned char *D_386820[][24];

int func_003F9698(void *a, void *b, void *c, const unsigned char *message)
{
    unsigned char *moby = D_386820[message[2]][message[0]];

    if (moby && moby[32] != 254 && moby[32] != 253) {
        unsigned char *state = *(unsigned char **)(moby + 104);

        if (!state[108])
            state[108] = message[1];
    }
    return 3;
}
