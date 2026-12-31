// shelf-compile-profile: g8_opt_stack_eeas_loop6_g1
// shelf-hoist-only: D_001DBF28 D_001DBF30

typedef struct {
    char pad[6676];
    unsigned char local;
    char gap[2867];
    int index;
} Player;

typedef struct {
    char pad[24];
    float height;
    char gap[4];
    unsigned char mode;
    char gap2[15];
    unsigned char alpha, state;
    short count;
    unsigned short flags;
    char reserved[50];
    Player **owner;
    char gap3[12];
    int style;
    char extra[46];
    short type;
    char tail[84];
} Moby;


extern int D_00242A94;
extern int D_001DBF28[2];
extern float D_001DBF30;
extern Moby *D_002485DC, *D_002485E4;
extern Moby *vaMobyCreateFunc_Metropolis(int, int);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(Moby *);

Moby *oClass1935CreateForPlayer_Metropolis(Player *player)
{
    Moby *moby;
    Player **owner;
    Moby *p;

    if (!D_00242A94 && player->local)
        return 0;

    moby = vaMobyCreateFunc_Metropolis(0x1935, 128);
    if (moby) {
        owner = moby->owner;
        if (D_001DBF30 == 0.0f) {
            for (p = D_002485DC; p < D_002485E4; ++p) {
                if (p->type == 0x1c57) {
                    D_001DBF30 = p->height + 10.0f;
                    break;
                }
            }
        }

        moby->alpha = 255;
        moby->state = 1;
        moby->flags |= 0x110;
        moby->count = 0;
        moby->mode = 0;
        moby->style = D_001DBF28[player->index];
        *owner = player;
        moby->flags |= 0x41;
        mobyRefreshTransformBoundsAndGrid_Metropolis(moby);
    }
    return moby;
}
