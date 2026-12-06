/* shelf-compile-profile: opt_stack */

typedef struct {
    unsigned char pad0[0x1c];
    void *owner;
    unsigned char pad1[0x38];
    unsigned int flags;
    unsigned char pad2[0x24];
} SoundCh;

typedef struct {
    unsigned char pad[0x6d];
    unsigned char unk6d;
} Owner;

extern SoundCh D_001FE260[];
extern void soundStopHandle_Metropolis(int ch);

void soundStopHandlesForOwner_Metropolis(Owner *owner, int a1) {
    if (owner != 0) {
        SoundCh *ch = D_001FE260;
        int i;

        for (i = 0; i < 52; i++, ch++) {
            if (owner == ch->owner && (a1 == 0 || (ch->flags & 4))) {
                soundStopHandle_Metropolis(i);
            }
        }
        owner->unk6d = 255;
    }
}
