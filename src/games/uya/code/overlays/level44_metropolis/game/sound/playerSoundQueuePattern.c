// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8

typedef unsigned char u8;
typedef struct {
    u8 id, loop, output, modulate;
    short wait, life, tick, rise, fall;
    u8 range, base;
} Sound;
extern Sound D_00249A80[][8];

int playerSoundQueuePattern_Metropolis(Sound *pattern, u8 *player)
{
    int channel = 0;
    int count, available, slot;

    if (player) {
        if (player[1367] == 255)
            return 0;
        channel = player[1356] * 4 + player[1367];
    }

    for (count = 0; count < 8 && pattern[count].id != 255; count++)
        ;

    /* Confirm capacity before writing any part of the pattern. */
    available = 0;
    for (slot = 0; slot < 8 && available < count; slot++) {
        if (!D_00249A80[channel][slot].id)
            available++;
    }
    if (available != count)
        return -1;

    for (available = 0; available < count; available++) {
        for (slot = 0; slot < 8 && D_00249A80[channel][slot].id; slot++)
            ;
        if (slot < 8) {
            D_00249A80[channel][slot].id = pattern[available].id;
            D_00249A80[channel][slot].loop = pattern[available].loop;
            D_00249A80[channel][slot].output = pattern[available].output;
            D_00249A80[channel][slot].modulate = pattern[available].modulate;
            D_00249A80[channel][slot].wait = pattern[available].wait;
            D_00249A80[channel][slot].life = pattern[available].life;
            D_00249A80[channel][slot].tick = pattern[available].tick;
            D_00249A80[channel][slot].rise = pattern[available].rise;
            D_00249A80[channel][slot].fall = pattern[available].fall;
            D_00249A80[channel][slot].range =
                pattern[available].range - pattern[available].base;
            D_00249A80[channel][slot].base = pattern[available].base;
            if (D_00249A80[channel][slot].rise + D_00249A80[channel][slot].fall == 0)
                D_00249A80[channel][slot].rise++;
        }
    }

    return slot;
}
