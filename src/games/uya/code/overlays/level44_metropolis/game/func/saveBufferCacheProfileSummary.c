// shelf-compile-profile: g8_opt_stack

typedef struct {
    /* Field names refer to source offsets in the save buffer. */
    int word10, word1C, byte4E, wordA4;
    unsigned char extra[8];
    int invalid;
} Summary;

typedef struct {
    int pad[12];
    Summary profiles[4];
} Card;

extern Card D_1A4560[];
extern int saveBufferValidateChecksum_Metropolis(const unsigned char *buf);

void saveBufferCacheProfileSummary_Metropolis(const unsigned char *buf, int card, int slot)
{
    int valid = saveBufferValidateChecksum_Metropolis(buf);

    D_1A4560[card].profiles[slot].invalid = !valid;

    buf += 0x10;
    D_1A4560[card].profiles[slot].word10 = *(const int *)buf;
    buf += 0x0c;
    D_1A4560[card].profiles[slot].word1C = *(const int *)buf;
    D_1A4560[card].profiles[slot].byte4E = buf[0x32];
    buf += 0x88;
    D_1A4560[card].profiles[slot].wordA4 = *(const int *)buf;
    __builtin_memcpy(D_1A4560[card].profiles[slot].extra, buf + 12, 8);
}
