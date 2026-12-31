// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned char u8;

int bitstreamReadBits_Metropolis(u8 *data, int *pos, u8 bits)
{
    int offset = *pos % 8;
    u8 take;
    u8 shift;
    register int mask __asm__("$3");
    register int left __asm__("$5");
    register unsigned part __asm__("$2");
    register unsigned result __asm__("$4");

    /* Consume the first partial byte before advancing to whole bytes. */
    data += *pos / 8;
    if (bits > 8 - offset) {
        take = 8 - offset;
        shift = 0;
    } else {
        take = bits;
        shift = 8 - (bits + offset);
    }
    *pos += take;
    mask = ((255 >> (8 - take)) << shift) & 255;
    left = bits - take;
    part = (*data & mask) >> shift;
    result = part << left;
    bits = left;

    while (bits) {
        ++data;
        if (bits > 8) {
            shift = 0;
            take = 8;
        } else {
            take = bits;
            shift = 8 - bits;
        }
        *pos += take;
        mask = ((255 >> (8 - take)) << shift) & 255;
        result |= (unsigned)((*data & mask) >> shift) << (bits - take);
        bits -= take;
    }
    return result;
}
