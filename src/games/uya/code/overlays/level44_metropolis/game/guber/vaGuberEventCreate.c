/* shelf-compile-profile: g8_opt_stack */
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    u32 field0 : 4;
    u32 field1 : 6;
    u32 field2 : 3;
    u32 pad0 : 19;
    u32 unk04;
    u32 uid;
    u8 pad0C[0x44];
    int unk50;
    u8 unk54;
    u8 unk55;
} GuberEvent;

typedef struct {
    int unk00;
    int unk04;
    int unk08;
} Unk1A5E50;

extern Unk1A5E50 D_1A5E50;
extern GuberEvent *guberEventAlloc_Metropolis(void);
extern void guberEventSetTiming_Metropolis(GuberEvent *, int, int);

GuberEvent *vaGuberEventCreate_Metropolis(u32 *uidPtr, int eventType, int a2, int a3) {
    GuberEvent *ev = guberEventAlloc_Metropolis();
    ev->field0 = eventType;
    ev->uid = *uidPtr;
    ev->field1 = 0;
    ev->field2 = D_1A5E50.unk08;
    ev->unk54 = 0;
    ev->unk50 = -1;
    ev->unk55 = 1;
    guberEventSetTiming_Metropolis(ev, a2, a3);
    return ev;
}
