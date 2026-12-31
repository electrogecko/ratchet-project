typedef struct {
    /* 0x00 */ int id;
    /* 0x04 */ int time;
} Entry; /* 0x08 */


extern Entry D_001DBA28[8];
extern struct {
    /* 0x000 */ int pad[2];
    /* 0x008 */ int index;
    /* 0x00c */ char gap[284];
    /* 0x128 */ int time;
} D_001A5E50;
extern int D_00386820[][24];

int func_003F7930(void)
{
    int i, j;

    for (i = 0; i < 24; i++) {
        if (D_00386820[D_001A5E50.index][i])
            continue;

        for (j = 0; j < 8; j++) {
            if (D_001DBA28[j].id == i) {
                if (D_001DBA28[j].time > D_001A5E50.time - 2000)
                    break;
                /* Recheck the ID before releasing an expired slot. */
                if (D_001DBA28[j].id == i)
                    D_001DBA28[j].id = -1;
            }
        }
        if (j < 8)
            continue;

        for (j = 0; j < 8; j++) {
            if (D_001DBA28[j].id == -1) {
                D_001DBA28[j].id = i;
                D_001DBA28[j].time = D_001A5E50.time;
                break;
            }
        }
        /* Selection succeeds even when there is no room to cache it. */
        return i;
    }
    return -1;
}
