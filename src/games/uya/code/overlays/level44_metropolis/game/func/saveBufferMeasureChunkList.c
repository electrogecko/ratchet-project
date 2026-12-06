/* shelf-compile-profile: shared */
int saveBufferMeasureChunkList_Metropolis(const unsigned char *descriptors)
{
    int size = 8;

    while (*(const unsigned int *)descriptors != 0) {
        size += 8;
        size += *(const int *)(descriptors + 4);
        size = (size + 3) & ~3;
        descriptors += 0x10;
    }
    return size + 8;
}
