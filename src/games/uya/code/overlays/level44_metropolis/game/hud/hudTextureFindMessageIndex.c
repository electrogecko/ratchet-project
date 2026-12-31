// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8

typedef struct { // 0x08
    /* 0x00 */ unsigned short id;
    /* 0x02 */ unsigned short data[3];
} Message;

extern Message *D_0024837C;
int hudTextureFindMessageIndex_Metropolis(int id)
{
    int i = 0;
    while (D_0024837C[i].id != 65535 && D_0024837C[i].id != id) ++i;
    return i < 1024 ? i : -1;
}
