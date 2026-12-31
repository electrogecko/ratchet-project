// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct Guber Guber;

typedef struct { // 0x20
    /* 0x000 */ char pad[28];
    /* 0x01c */ int (*check)(Guber *, int);
} Methods;

struct Guber { // 0x18
    /* 0x000 */ int uid;
    /* 0x004 */ char pad[16];
    /* 0x014 */ Methods *methods;
};

typedef struct { // 0x34
    /* 0x000 */ char pad[48];
    /* 0x030 */ Guber *owner;
} State;

typedef struct Moby { // 0xbc
    /* 0x000 */ char pad[104];
    /* 0x068 */ State *data;
    /* 0x06c */ char gap[62];
    /* 0x0aa */ short oClass;
    /* 0x0ac */ char gap1[12];
    /* 0x0b8 */ struct Moby *parent;
} Moby;

typedef struct { // 0x254c
    /* 0x000 */ char pad[9420];
    /* 0x24cc */ int uid;
    /* 0x24d0 */ int weapon;
    /* 0x24d4 */ char gap[116];
    /* 0x2548 */ int team;
} Player;

extern Guber *vaGetFilteredDamagerGuberObject_Metropolis(Moby *);
extern Guber *vaGuberGetObjectByMoby_Metropolis(Moby *);

int playerWhoHitMe_Metropolis(Player *player, Moby *moby, int record)
{
    int found = 0;
    Guber *obj = moby ? vaGetFilteredDamagerGuberObject_Metropolis(moby) : 0;

    if (obj) {
        if (obj->methods->check(obj, player->team)) {
            goto filtered;
        }
        switch (moby->oClass) {
        case 4245: player->weapon = 1; break;
        case 4231: player->weapon = 2; break;
        case 4246: case 4247: player->weapon = 3; break;
        case 4236: player->weapon = 4; break;
        case 6315: player->weapon = 10; break;
        case 4249: player->weapon = 6; break;
        case 4260: player->weapon = 7; break;
        case 4239: player->weapon = 5; break;
        default: player->weapon = -1; break;
        }
        player->uid = obj->uid;
    } else {
        while (moby && moby->parent && moby->parent != moby) {
            short cls = moby->oClass;

            /* Preserve the class comparison tree while walking projectile parents. */
            if (cls == 6876) goto next;
            if (cls <= 6876) {
                if (cls == 4248) goto weapon_six;
                if (cls <= 4248) {
                    if (cls == 4234) goto weapon_five;
                    if (cls <= 4234) {
                        if (cls == 4231) goto weapon_two;
                        if (cls == 4233) goto weapon_four;
                        goto next;
                    }
                    if (cls == 4244) goto weapon_one;
                    if (cls <= 4244) {
                        if (cls == 4239) goto weapon_owner;
                        goto next;
                    }
                    if (cls == 4246) goto weapon_three;
                    goto next;
                }
                if (cls == 6315) goto weapon_ten;
                if (cls > 6315) goto next;
                if (cls == 5851) goto next;
                if (cls > 5851) goto next;
                if (cls == 4260) goto weapon_seven;
                goto next;
            }
            /* These classes continue the walk without assigning a weapon. */
            switch (cls) {
            case -32768 ... 7422: case 7769: case 7799: case 7800:
                obj = 0;
            }
            goto next;
weapon_one:
            player->weapon = 1;
            goto next;
weapon_two:
            player->weapon = 2;
            goto next;
weapon_three:
            player->weapon = 3;
            goto next;
weapon_five:
            player->weapon = 5;
            goto next;
weapon_four:
            player->weapon = 4;
            goto next;
weapon_ten:
            player->weapon = 10;
            goto next;
weapon_six:
            player->weapon = 6;
            goto next;
weapon_seven:
            player->weapon = 7;
            goto next;
weapon_owner:
            {
                State *p;
                player->weapon = 5;
                p = moby->data;
                if (p && p->owner) {
                    found = 1;
                    if (p->owner->methods->check(p->owner, player->team)) {
                        player->weapon = -1;
                        return 0;
                    }
                    player->uid = p->owner->uid;
                }
            }
next:
            if (found)
                return 1;
            moby = moby->parent;
        }
        if (!found) {
            obj = vaGuberGetObjectByMoby_Metropolis(moby);
            if (obj) {
                if (obj->methods->check(obj, player->team)) {
filtered:
                    if (record)
                        player->uid = obj->uid;
                    return 0;
                }
                player->uid = obj->uid;
            }
        }
    }
    return 1;
}
