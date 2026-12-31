extern unsigned short D_1FC4C0[];
extern int D_002412A8, D_001DA124, D_002412AC;
extern int (*D_001DA108)(int);
extern void (*D_001DA10C)(int);
extern void vaUpdateParts_Metropolis(void);

int levelTickSceneLoadCallbacks_Metropolis(int arg)
{
    int result;
    D_002412A8 = 6;
    ++D_1FC4C0[17];
    result = D_001DA108(arg);
    if (D_001DA124 & 16) vaUpdateParts_Metropolis();
    if (D_001DA10C) D_001DA10C(arg);
    ++D_002412AC;
    return result;
}

