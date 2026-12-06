/* shelf-compile-profile: opt_stack */

extern unsigned int saveBufferMeasureChunkList_Metropolis(void *);
extern char D_003B6B48[];

unsigned int saveBufferComputeChecksum_Metropolis(unsigned char *buf, unsigned int len) {
    unsigned int crc;
    unsigned char *end;
    if (saveBufferMeasureChunkList_Metropolis(D_003B6B48) < len) {
        return 0;
    }
    end = buf + len;
    crc = 0xedb88320U;
    for (; buf < end; buf++) {
        int bit;
        crc ^= (*buf << 8);
        for (bit = 7; bit >= 0; bit--) {
            if (crc & 0x8000) {
                crc = (crc << 1) ^ 0x1f45;
            } else {
                crc <<= 1;
            }
        }
    }
    return crc & 0xffff;
}
