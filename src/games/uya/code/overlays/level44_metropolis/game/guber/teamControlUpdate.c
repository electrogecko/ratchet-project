typedef unsigned char u8;
typedef struct {
    int links[8];
    int a, b, unused, index;
    unsigned int color;
    int group, unknown, child;
    int binding;
} State;
extern int D_002498F0;
extern int D_002498F4;
extern signed char *D_002417C0;
extern short *D_0028EAA0[];
extern int D_00248618;
extern u8 *D_002485DC;
extern struct { char pad[524]; struct {int pad[24], nodes[8];} *links; } D_0034F2E0;
extern void mobyTerrainInstanceMarkNearestDirty_Metropolis(u8 *, int);
extern void vaMobyDeleteFunc_Metropolis(u8 *);
extern void teamControlNotifyLinkedMobies_Metropolis(u8 *, int, int);
extern void guberMobyEnsureStatic_Metropolis(u8 *, int, int);
extern void teamControlRefreshLinkedMobyColors_Metropolis(u8 *, int);
extern void mobyTerrainInstanceUpdateBinding_Metropolis(u8 *, int *, int);

void teamControlUpdate_Metropolis(u8 *moby)
{
    State *p = *(State **)(moby + 104);

    if (!moby[32]) {
        int i;

        D_002498F0 = 0;
        D_002498F4 = 0;
        if (!D_002417C0[399]) {
            short *node;
            mobyTerrainInstanceMarkNearestDirty_Metropolis(moby, -1);
            if (p->child >= 0)
                vaMobyDeleteFunc_Metropolis(D_002485DC + p->child * 256);

            node = D_0028EAA0[p->group];
            while ((p->group & 255) != 255 && p->group <= D_00248618 && node &&
                   (node[-1] >= 0 || node == D_0028EAA0[p->group])) {
                u8 *obj = D_002485DC + ((*node & 0x7fff) << 8);
                if (!obj)
                    break;
                vaMobyDeleteFunc_Metropolis(obj);
                ++node;
            }
            teamControlNotifyLinkedMobies_Metropolis(moby, -1, 1);
            vaMobyDeleteFunc_Metropolis(moby);
            return;
        }

        guberMobyEnsureStatic_Metropolis(moby, -1, 1);
        p->index = -1;
        p->a = 0;
        p->b = 0;
        for (i = 0; i < 8; i++) {
            if (D_002485DC + D_0034F2E0.links->nodes[i] * 256 == moby) {
                p->index = i;
                break;
            }
        }
        moby[32] = 1;
        p->color = 0x80ffffff;
    }

    teamControlRefreshLinkedMobyColors_Metropolis(moby, 0);
    mobyTerrainInstanceUpdateBinding_Metropolis(moby, &p->binding, -1);
}
