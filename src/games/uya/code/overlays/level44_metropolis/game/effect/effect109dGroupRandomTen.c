/* shelf-compile-profile: g8_opt_stack */

extern float D_001DBEFC;
extern float D_001DBF00;

typedef struct {
    char pad0[0x10];
    int unk10[5];
    char pad24[0xE0 - 0x24];
    float unkE0[5][4];
} PVar;

typedef struct {
    char pad0[0x68];
    PVar *unk68;
} Moby;

int randomIntMod_Metropolis(int);
void randomScatterVectorSmall_Metropolis(float *, float, float);
int effect109dGroupHasNearbySibling_Metropolis(Moby *, int);
float vecLength_Metropolis(float *);
void vecNormalizeToLength_Metropolis(float *, float *, float);

void effect109dGroupRandomTen_Metropolis(Moby *a0) {
    PVar *pv = a0->unk68;
    int i;
    for (i = 0; i < 5; i++) {
        if (randomIntMod_Metropolis(10) == 0) {
            randomScatterVectorSmall_Metropolis(pv->unkE0[i], D_001DBEFC, D_001DBF00);
        }
        if (effect109dGroupHasNearbySibling_Metropolis(a0, pv->unk10[i]) != 0) {
            vecNormalizeToLength_Metropolis(pv->unkE0[i], pv->unkE0[i], vecLength_Metropolis(pv->unkE0[i]) * 0.5f);
        }
    }
}
