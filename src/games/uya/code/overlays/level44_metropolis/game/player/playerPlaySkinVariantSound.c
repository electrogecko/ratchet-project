/* shelf-compile-profile: g8_opt_stack */
typedef struct {
    char pad0[0xAA];
    short oclass;
} Moby;
typedef struct {
    char pad0[0x2524];
    Moby *f2524;
} Player;
void vaSoundMobyPlayFunc_Metropolis(int, int, Moby *);

void playerPlaySkinVariantSound_Metropolis(Player *a0) {
    int id;
    switch (a0->f2524->oclass) {
        case 7785:
            id = 27;
            break;
        case 6347:
        case 6876:
        case 7421:
        case 7769:
        case 7802:
            id = 28;
            break;
        case 7419:
        case 7420:
            id = 29;
            break;
        case 7784:
            id = 30;
            break;
        case 7687:
            id = 31;
            break;
        case 5851:
            id = 32;
            break;
        case 6349:
        case 7422:
        case 7756:
        case 7757:
        case 7811:
            id = 33;
            break;
        case 7781:
            id = 34;
            break;
        case 6348:
            id = 35;
            break;
        case 6351:
            id = 36;
            break;
        case 5916:
        default:
            id = 19;
            break;
    }
    vaSoundMobyPlayFunc_Metropolis(id, 0, a0->f2524);
}
