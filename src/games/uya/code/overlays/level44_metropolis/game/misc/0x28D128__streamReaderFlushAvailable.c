// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
struct FourBytes
{
    unsigned char b[4];
};

extern struct FourBytes D_00245938[];
extern void *g_streamReader_Metropolis;
extern void streamReaderGetWriteSpans_Metropolis(void *, unsigned int *, int *, unsigned int *, int *);
extern int streamCopyWrappedSpansAlt_Metropolis(unsigned int, int, unsigned int, int, void *, int, int, int);
extern void streamReaderProduceBytes_Metropolis(void *, int);
extern void streamDmaRingAlignProducedToSector_Metropolis(char *);

int streamReaderFlushAvailable_Metropolis(char *reader)
{
    struct FourBytes hdr;
    unsigned int p0, p1;
    int len0, len1;
    hdr = D_00245938[0];
    streamReaderGetWriteSpans_Metropolis(reader, &p0, &len0, &p1, &len1);
    if (len0 + len1 < 4)
    {
        return 0;
    }
    streamReaderProduceBytes_Metropolis(
        g_streamReader_Metropolis,
        streamCopyWrappedSpansAlt_Metropolis(
            (p0 & 0x0FFFFFFF) | 0x20000000, len0,
            (p1 & 0x0FFFFFFF) | 0x20000000, len1,
            &hdr, 4, 0, 0
        )
    );
    streamDmaRingAlignProducedToSector_Metropolis(reader + 0x48);
    if (*(int *)(reader + 0xA8) == 0)
    {
        *(int *)(reader + 0xA8) = 2;
    }
    return 1;
}
