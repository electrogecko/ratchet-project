// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8

typedef struct { // 0x14
    /* 0x00 */ int id;
    /* 0x04 */ int data[4];
} Mode;

extern Mode D_003BC280[];
int cameraFindModeTableIndex_Metropolis(int id)
{
    int i = 0;
    while (D_003BC280[i].id != -1 && D_003BC280[i].id != id) ++i;
    return i;
}
