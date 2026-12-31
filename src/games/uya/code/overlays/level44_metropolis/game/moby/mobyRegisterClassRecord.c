extern unsigned char D_0026E850[];
extern short D_0026E670[];
extern unsigned char *D_0026DE00[];
extern int D_002712F0[];
extern int D_002485C4, D_002485C0;
extern void mobyBindFunctionMapForOClass_Metropolis(int, int);
extern void mobyRelocateClassRecord_Metropolis(unsigned char *, int, int, int);

void mobyRegisterClassRecord_Metropolis(unsigned char *record, int data, int base, int id)
{
    if (!record) {
        mobyBindFunctionMapForOClass_Metropolis(id, 1);
        D_0026E850[id] = D_002485C4;
        D_002485C4++;
    } else {
        short *ids = D_0026E670;

        D_0026E850[id] = D_002485C0;
        ids[D_002485C0] = id;
        D_0026DE00[D_002485C0] = record;
        D_002712F0[D_002485C0] = record[45] << 10;
        if (record[45] == 255)
            D_002712F0[D_002485C0] = 0x100000;

        mobyRelocateClassRecord_Metropolis(record, data, base, id);
        mobyBindFunctionMapForOClass_Metropolis(id, 0);
        D_002485C0++;
    }
}
