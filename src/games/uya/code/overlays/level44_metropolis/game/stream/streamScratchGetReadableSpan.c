/* shelf-compile-profile: opt_stack */
#include "uya_overlay_types.h"

typedef struct {
    int unk0;
    int state;
    char pad[40];
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
} ScratchStream;

void streamScratchGetReadableSpan_Metropolis(ScratchStream *s, int *outPtr1, int *outLen1, int *outPtr2, int *outLen2) {
    if (s->unk0 == 0) {
        if (s->state != 4) {
            *outPtr1 = (int)&s->pad[s->unk30];
            *outLen1 = 40 - s->unk30;
            *outPtr2 = s->unk34;
            *outLen2 = s->unk40;
        } else {
            *outPtr1 = s->unk34;
            *outLen1 = s->unk40;
            *outPtr2 = 0;
            *outLen2 = 0;
        }
    } else {
        int a = s->unk40 - s->unk3C;
        int b = s->unk40 - s->unk38;
        if (a <= b) {
            *outPtr1 = s->unk34 + s->unk38;
            *outLen1 = a;
            *outPtr2 = 0;
            *outLen2 = 0;
        } else {
            *outPtr1 = s->unk34 + s->unk38;
            *outLen1 = s->unk40 - s->unk38;
            *outPtr2 = s->unk34;
            *outLen2 = a - (s->unk40 - s->unk38);
        }
    }
}
