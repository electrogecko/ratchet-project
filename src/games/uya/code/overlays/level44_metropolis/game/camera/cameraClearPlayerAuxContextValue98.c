/* shelf-compile-profile: opt_stack */
typedef unsigned char u8;
typedef int s32;
#define NULL 0

typedef struct {
    u8 pad[0x124];
    u8 *aux;
    u8 pad2[0x460 - 0x128];
} CamSlot;

extern u8 D_24A040[];

void cameraClearPlayerAuxContextValue98_Metropolis(s32 idx) {
    u8 *aux = ((CamSlot *)(idx * 0x460 + D_24A040))->aux;
    if (aux != NULL) {
        *(s32 *)(aux + 0x98) = 0;
    }
}
