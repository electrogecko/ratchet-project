// shelf-compile-profile: g32_opt_stack_ps2eeas_g32

typedef unsigned char u8;
typedef struct {
    char pad[6676];
    u8 local, pad1[2867];
    int team;
    char pad2[12];
    int *session;
} Player;

typedef struct {
    char pad[136];
    float times[13];
    u8 ready, enabled;
} Match;

extern Player *D_002494A0[8];
extern Match D_001A5E50;
extern float D_001A6BDC[], D_001A6BC8[];
extern int *D_002417C0;
extern void func_11D534(void *, int, int);
extern int func_197640(int);
extern void func_1962F8(void);

void matchStateApplyElapsedTimeAdjustment_Metropolis(void)
{
    u8 seen[8];
    int i, j, players = 0, teams = 0, local = 0;

    func_11D534(seen, 0, 8);
    D_001A5E50.enabled = 1;

    for (i = 0; i < 8; ++i) {
        if (D_002494A0[i]) {
            int team;
            int id;

            if (!seen[D_002494A0[i]->team]) {
                seen[D_002494A0[i]->team] = 1;
                ++teams;
            }
            ++players;
            if (D_002494A0[i]->local)
                ++local;

            id = *D_002494A0[i]->session;
            team = D_002494A0[i]->team;
            for (j = i + 1; j < 8; ++j) {
                if (D_002494A0[j] && *D_002494A0[j]->session == id && D_002494A0[j]->team != team) {
                    D_001A5E50.enabled = 0;
                    break;
                }
            }
        }
    }

    if (local >= 2 && D_001A6BDC[0] <= 0.0f)
        D_001A5E50.enabled = 0;
    if (!D_001A5E50.enabled || players < 2 || teams < 2)
        D_001A5E50.enabled = 0;

    D_001A5E50.ready = 1;
    if (D_001A5E50.enabled) {
        D_001A5E50.times[func_197640(D_002417C0[96])] -= D_001A6BC8[0];
        func_1962F8();
    }
}
