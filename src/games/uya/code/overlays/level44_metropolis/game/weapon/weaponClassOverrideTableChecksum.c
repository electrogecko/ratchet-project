// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

extern unsigned char D_001A6F10[468];
extern unsigned int D_003A04A8[256];

unsigned int weaponClassOverrideTableChecksum_Metropolis(void)
{
    int result = -1;
    unsigned char *start = D_001A6F10;
    unsigned char *end = start + 468;
    int offset = (int)start % 16;
    unsigned int *p;
    int *out;
    int crc;

    /* Only complete aligned 16-byte blocks participate. */
    if (offset)
        start += 16 - offset;
    offset = (int)end % 16;
    if (offset)
        end -= offset;
    p = (unsigned int *)start;
    out = &result;
    crc = result;
    while (p < (unsigned int *)end) {
        crc ^= *p++;
        crc = ((unsigned int)crc >> 8) ^ D_003A04A8[crc & 255];
        crc = ((unsigned int)crc >> 8) ^ D_003A04A8[crc & 255];
        crc = ((unsigned int)crc >> 8) ^ D_003A04A8[crc & 255];
        crc = ((unsigned int)crc >> 8) ^ D_003A04A8[crc & 255];
    }
    *out = crc;
    return result;
}
