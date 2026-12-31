// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8

struct FunctionTable {
    void (*callbacks[9])(void);
};

struct ClassBinding {
    int oClass;
    void *data;
    struct FunctionTable *table;
};

extern struct ClassBinding D_003BB100[];
extern struct FunctionTable D_003BB778[];
extern void *D_270850[], *D_26E1C0[];
extern unsigned char D_270A50[], D_26E580[];
extern int D_002485C0, D_002485C4;

void mobyBindFunctionMapForOClass_Metropolis(int oClass, int alternate)
{
    int i;

    for (i = 0; D_003BB100[i].oClass != -1; ++i) {
        if (D_003BB100[i].oClass == oClass)
            break;
    }

    /* The sentinel maps unknown classes to null data and the first table. */
    if (alternate) {
        D_270850[D_002485C4] = D_003BB100[i].data;
        D_270A50[D_002485C4] = D_003BB100[i].table - D_003BB778;
    } else {
        D_26E1C0[D_002485C0] = D_003BB100[i].data;
        D_26E580[D_002485C0] = D_003BB100[i].table - D_003BB778;
    }
}
