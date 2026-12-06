/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef struct {
    u8 pad[128];
} SoundSlot;
typedef struct {
    u8 pad0[0xd0];
    u8 fd0;
    u8 padd1[0xb];
    int fdc;
    u8 pade0[0x20];
    int f100;
} SoundHeader;
extern SoundSlot D_001FE1A0[52];
void soundStopHandle_Metropolis(unsigned int a0) {
    if (a0 < 52) {
        SoundHeader* s = (SoundHeader*)&D_001FE1A0[a0];
        if (s->fd0 == 7) {
            s->fdc = 0;
            s->f100 = 0;
            s->fd0 = 0;
        } else if (s->fd0 != 0 && s->fd0 != 6) {
            s->fd0 = 4;
        }
    }
}
