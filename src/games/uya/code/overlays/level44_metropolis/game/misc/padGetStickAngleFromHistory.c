// shelf-compile-profile: g8_opt_stack_noczd_eeas_loop6_g8

typedef struct {
    unsigned char bytes[398];
    short cursor;
    int count;
    unsigned char reserved[196];
    float angle[30];
    unsigned char tail[1472 - 720];
} PadHistory;

extern PadHistory g_padStates_Metropolis[8];

float padGetStickAngleFromHistory_Metropolis(int frames, PadHistory *input)
{
    register int age __asm__("$6") = frames;
    int pos;
    PadHistory *pad;

    if (input) {
        pad = input;
    } else {
        pad = g_padStates_Metropolis;
    }

    if (age > pad->count)
        age = pad->count;
    pos = pad->cursor - age + 30;
    return pad->angle[pos % 30];
}
