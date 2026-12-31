// shelf-compile-profile: g8_opt_stack

typedef struct SaveChunk {
    unsigned char *data;
    unsigned size;
    int type;
    int reserved;
} SaveChunk;

extern void memFill32_Metropolis(unsigned *, unsigned, int);
extern void memCopy_Metropolis(void *, const void *, int);
extern unsigned saveBufferComputeChecksum_Metropolis(unsigned char *, unsigned);

unsigned saveBufferBuildFromChunkList_Metropolis(unsigned char *buffer, int index, const SaveChunk *chunks)
{
    unsigned char *dest = buffer + 8;
    int total = 0;

    if (chunks->data) {
        const SaveChunk *chunk = chunks;

        do {
            unsigned char *source = chunk->data + index * chunk->size;

            *(int *)dest = chunk->type;
            *(unsigned *)(dest + 4) = chunk->size;
            dest += 8;
            total += 8;

            if (chunk->type == 6000)
                memFill32_Metropolis((unsigned *)dest, 0, chunk->size);
            else
                memCopy_Metropolis(dest, source, chunk->size);

            dest += chunk->size;
            total += chunk->size;
            dest = (unsigned char *)(((int)dest + 3) & ~3);
            total = (total + 3) & ~3;
            chunk++;
        } while (chunk->data);
    }

    /* Include the terminator in the payload length and checksum. */
    *(int *)dest = -1;
    *(unsigned *)(dest + 4) = 0;
    total += 8;
    *(unsigned *)(buffer + 4) = saveBufferComputeChecksum_Metropolis(buffer + 8, total);
    *(unsigned *)buffer = total;
    return total + 8;
}
