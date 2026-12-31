// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned char u8;
typedef struct Moby Moby;

typedef struct {
    u8 pad[48];
    int time;
    u8 pad1[12];
    int reset, unused, state;
    u8 pad2[6];
    short active;
    Moby *target;
    int duration, id;
} Mine;

struct Moby {
    u8 pad[16];
    float pos[4];
    u8 state, spare[15], opacity, tail[55];
    Mine *mine;
    u8 pad2[80], mode;
};

typedef struct {
    float pos[3];
    int time;
    unsigned type;
    int uid;
    unsigned packed;
} Event;

typedef struct Guber {
    u8 pad[20];
    Moby *(**methods)(struct Guber *);
} Guber;

extern void *D_002494A0[];
extern Moby *mineShotFindByPlayerAndShortId_Metropolis(int, int);
extern void playerRememberMineShotShortId_Metropolis(void *, int);
extern Guber *vaGuberGetObjectByUID_Metropolis(int);
extern float vecDistance_Metropolis(float *, float *);
extern int vaSoundMobyPlayFunc_Metropolis(int, int, Moby *);
extern float vecDistanceSquared_Metropolis(float *, float *);

void mineShotHandleVehicleWeaponEvent0d_Metropolis(Event *event)
{
    int owner = event->packed >> 16;
    int id = event->packed & 0xffff;
    Moby *obj = mineShotFindByPlayerAndShortId_Metropolis(owner, id);
    Mine *mine;

    if (!obj) {
        if (event->type != 64)
            return;
        {
            void *player;
            register int offset __asm__("$2") = owner << 2;
            void **table = D_002494A0;

            /* Keep the player table offset in v0 across the missing-mine path. */
            __asm__ ("" : "+r"(offset));
            player = *(void **)(offset + (unsigned)table);
            if (player)
                playerRememberMineShotShortId_Metropolis(player, id);
        }
        return;
    }

    mine = obj->mine;
    switch (event->type) {
    case 16:
        if (!event->uid)
            obj->mode = 1;
        else
            mine->id = -1;
        obj->opacity = 255;
        break;

    case 32:
    {
        Guber *g;
        Moby *target;

        if (mine->time && mine->time < event->time)
            return;
        mine->time = event->time;
        g = vaGuberGetObjectByUID_Metropolis(event->uid);
        target = g->methods[4](g);
        if (target && target->state != 254 && target->state != 253) {
            if (vecDistance_Metropolis(obj->pos, target->pos) > 20.0f)
                return;
            if (obj->state & 16) {
                mine->target = target;
                mine->duration = 600;
            } else {
                obj->state |= 16;
                vaSoundMobyPlayFunc_Metropolis(0, 0, obj);
                {
                    int mode;
                    register int duration __asm__("$3");
                    int active;

                    duration = 600;
                    active = 1;
                    mode = 7;
                    mine->target = target;
                    mine->state = mode;
                    mine->duration = duration;
                    mine->active = active;
                    mine->reset = 0;
                }
            }
        }
        break;
    }

    case 64:
    {
        float pos[4] __attribute__((aligned(16)));

        pos[0] = event->pos[0];
        pos[1] = event->pos[1];
        pos[2] = event->pos[2];
        pos[3] = 0;
        if (vecDistanceSquared_Metropolis(obj->pos, pos) > 15.0f) {
            register int alpha __asm__("$2") = 255;
            register int mode __asm__("$4") = 1;

            obj->opacity = alpha;
            obj->mode = mode;
            {
                void *player;
                int offset = owner << 2;
                register void **table __asm__("$2");

                /* Finish the mode write before looking up the owning player. */
                __asm__ ("" : "+r"(offset) : "m"(obj->mode));
                table = D_002494A0;
                player = *(void **)(offset + (unsigned)table);
                if (player)
                    playerRememberMineShotShortId_Metropolis(player, id);
            }
        }
        break;
    }
    }
}
