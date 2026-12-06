/* shelf-compile-profile: opt_stack */
extern unsigned int saveBufferComputeChecksum_Metropolis(const void *, int);

int saveBufferValidateChecksum_Metropolis(const unsigned char *buf)
{
    int ok = 0;
    unsigned int expected = *(const unsigned int *)(buf + 4);
    int len = *(const int *)buf;

    if (expected != 0) {
        ok = saveBufferComputeChecksum_Metropolis(buf + 8, len) == expected;
    }
    return ok;
}
