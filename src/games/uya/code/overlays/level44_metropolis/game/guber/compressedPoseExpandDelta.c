// shelf-compile-profile: g32_opt_stack_ps2eeas_g32
// shelf-hoist-only: D_001DACB8

typedef unsigned char u8;
typedef unsigned short u16;

typedef struct { u8 data[20]; } Pose;

extern const Pose D_001DACB8;
extern void memCopy_Metropolis(void *, const void *, int);
extern int bitstreamReadBits_Metropolis(u8 *, int *, u8);
extern float func_001369d0(float);

int compressedPoseExpandDelta_Metropolis(u8 mask, Pose *dest)
{
    u8 input[48] __attribute__((aligned(16)));
    u16 bits;
    int cursor;
    int prior = 0xffff;
    int j, mark, done;
    int i;
    int item, next;
    u8 *stream;
    int used;

    /* Save the compressed bytes before expanding the records in place. */
    memCopy_Metropolis(input, dest, 48);
    memCopy_Metropolis(dest, &D_001DACB8, 20);
    memCopy_Metropolis(dest + 1, &D_001DACB8, 20);
    memCopy_Metropolis(dest + 2, &D_001DACB8, 20);
    memCopy_Metropolis(dest + 3, &D_001DACB8, 20);
    memCopy_Metropolis(dest[0].data + 6, input, 2);
    memCopy_Metropolis(dest[1].data + 6, input + 2, 2);
    memCopy_Metropolis(dest[2].data + 6, input + 4, 2);
    memCopy_Metropolis(dest[3].data + 6, input + 6, 2);

    stream = &input[8];
    cursor = 0;
    bits = prior;

    for (i = 0; i < 4; i = next) {
        item = i;
        if (i > 0) {
            int k = i - 1;
            prior = dest[k].data[2] | (dest[k].data[3] << 8);
        } else {
            cursor = 0;
        }
        next = i + 1;
        bits = prior;

        if ((mask >> i) & 1) {
            mark = cursor;
            j = 0;
            do {
                int bit = bitstreamReadBits_Metropolis(stream, &cursor, 4);
                ++j;
                bits ^= 1 << bit;
                done = bitstreamReadBits_Metropolis(stream, &cursor, 1) != 0;
                if (done)
                    break;
            } while (j < 3);

            /* Three unterminated changes signal a full value. Re-read the
             * four nibbles, skipping their separator bits. */
            if (j == 3 && !done) {
                cursor = mark;
                bits = 0;
                bits |= bitstreamReadBits_Metropolis(stream, &cursor, 4) << 12;
                bitstreamReadBits_Metropolis(stream, &cursor, 1);
                bits |= bitstreamReadBits_Metropolis(stream, &cursor, 4) << 8;
                bitstreamReadBits_Metropolis(stream, &cursor, 1);
                bits |= bitstreamReadBits_Metropolis(stream, &cursor, 4) << 4;
                bitstreamReadBits_Metropolis(stream, &cursor, 1);
                bits |= bitstreamReadBits_Metropolis(stream, &cursor, 4);
            }
        }
        memCopy_Metropolis(dest[item].data + 2, &bits, 2);
    }

    used = 8 + (int)func_001369d0(cursor * 0.125f);
    memCopy_Metropolis(dest + 4, input + used, 17);
    return used;
}
