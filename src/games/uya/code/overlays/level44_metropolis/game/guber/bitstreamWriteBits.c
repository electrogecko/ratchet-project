// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned char u8;

void bitstreamWriteBits_Metropolis(u8 *data, int x, int *pos, u8 bits)
{
    register int value __asm__("$11") = x;
    int offset = *pos % 8;
    u8 take, shift;
    int left;
    register int mask __asm__("$3");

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
    mask = (255 >> (8 - take)) & 255;
    left = bits - take;
    *data = (*data & ~(mask << shift)) | ((mask & (value >> left)) << shift);
    bits = left;

    while (bits) {
        register int mask __asm__("$2");

        ++data;
        if (bits > 8) {
            shift = 0;
            take = 8;
        } else {
            take = bits;
            shift = 8 - bits;
        }
        *pos += take;
        mask = (255 >> (8 - take)) & 255;
        left = bits - take;
        bits = left;
        *data = (*data & ~(mask << shift)) | ((mask & (value >> left)) << shift);
    }
}
