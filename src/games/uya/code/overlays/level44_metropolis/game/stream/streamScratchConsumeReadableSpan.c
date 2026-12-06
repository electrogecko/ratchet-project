/* shelf-compile-profile: opt_stack_nosplit */

typedef struct {
    int unk00;
    int unk04;
    int pad[10];
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
} StreamScratch;

void streamScratchConsumeReadableSpan_Metropolis(StreamScratch *s, int a1) {
    if (s->unk00 == 0) {
        if (s->unk04 != 4) {
            int rem = 40 - s->unk30;
            int take = (rem < a1) ? rem : a1;

            s->unk30 += take;
            if (s->unk30 >= 40) {
                s->unk00 = 1;
            }
            a1 -= take;
        } else {
            s->unk00 = 1;
        }
    }
    if (s->unk04 == 3) {
        s->unk40 = (s->unk40 / 256) * 256;
    }
    s->unk38 = (s->unk38 + a1) % s->unk40;
    s->unk3c += a1;
    s->unk44 += a1;
}
