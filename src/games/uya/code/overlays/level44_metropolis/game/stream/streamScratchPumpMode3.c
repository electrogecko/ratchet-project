// shelf-compile-profile: g8_opt_stack_noczd_ps2eeas_g8

typedef struct {
    int state;
    int pad[5];
    int channels, stride;
    int reserved[5];
    unsigned char *src;
    int write, used, capacity;
    int unknown[3], copied, extra[3], cursor;
} Scratch;

extern unsigned char D_002D9CA0[], D_002E1BA0[];
extern int func_194EE8(void);
extern void streamDmaKickAndFlush_Metropolis(Scratch *s, unsigned char *data, int bytes, int dst);

void streamScratchPumpMode3_Metropolis(Scratch *s)
{
    int available = 0;

    switch (s->state) {
    case 1:
        if (s->used < 4096)
            return;
        available = 4096 - s->copied;
        break;
    case 2:
        available = (func_194EE8() - s->cursor) & 4095;
        break;
    case 3:
        return;
    }
    while (available >= 256 && s->used >= s->channels * 256) {
        int channel;
        for (channel = 0; channel < s->channels; channel++) {
            unsigned char *in = s->src + (s->write - s->used + s->capacity) % s->capacity;
            unsigned char *out = D_002E1BA0;
            int n = 0;

            /* Pull one 256-byte block from the interleaved source. */
            in += channel * s->stride;
            while (n < 256) {
                int j;
                for (j = 0; j < s->stride; j++) {
                    *out++ = *in++;
                    n++;
                }
                in += s->stride * (s->channels - 1);
            }
            /* D_002E1BA0 is the final 256 bytes of D_002D9CA0. */
            if (s->cursor + 256 == 4096)
                D_002D9CA0[32753] = 3;
            if (s->cursor == 0) {
                unsigned char *tail = D_002D9CA0 + 32512;
                tail[1] = 6;
                tail[17] = 2;
            }
            streamDmaKickAndFlush_Metropolis(s, D_002E1BA0, 256, channel * 4096 + s->cursor);
        }
        s->cursor = (s->cursor + 256) % 4096;
        s->used -= s->channels * 256;
        s->copied += 256;
        available -= 256;
    }
}
