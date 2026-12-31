// shelf-compile-profile: g32_opt_stack_ps2eeas_g32

typedef unsigned char u8;
typedef struct {
    unsigned flags;
    int tick;
} Event;

typedef struct {
    float progress, last;
    int time, claim;
    int pad, timer;
    float angle;
    int pad2, spawn, elapsed;
    float blendA, blendB, turns;
    int toggle;
    u8 pad3[24];
    int owner;
    u8 pad4[8];
    int value;
} State;

typedef struct {
    u8 pad[32];
    u8 state, gap[15];
    u8 opacity, gap2[55];
    State *p;
} Moby;

typedef void (*SetState)(u8 *, int, int, int, int);

extern u8 *D_002494A0[8];
extern float D_0024A040[][280];
extern u8 *D_00248680;
extern void guberEventReadBytes_Metropolis(Event *, void *, int);
extern void oClass1935ClearPlayerClaim_Metropolis(Moby *, int);
extern void cameraRequestScriptedMode_Metropolis(int, float *, float *, int, int, int);
extern void cameraSetScriptedModeEndVector_Metropolis(int, u8 *);
extern void cameraSetScriptedModeStartVector_Metropolis(int, u8 *);
extern void cameraSetScriptedModeBlendParams_Metropolis(int, float, float);
extern void mobySetStateAndRememberPrevious_Metropolis(Moby *, int, int);

void oClass1935HandleGuberEvent_Metropolis(Moby *obj, Event *event)
{
    int type = event->flags & 15;
    State *p = obj->p;
    u8 reset;
    int id, stamp;
    float progress;
    int force, value;
    u8 *player;

    switch (type) {
    case 1: {
        int accept;

        guberEventReadBytes_Metropolis(event, &id, 4);
        guberEventReadBytes_Metropolis(event, &stamp, 4);

        if (id == -1) {
            if (stamp > p->claim) {
                p->claim = stamp;
                oClass1935ClearPlayerClaim_Metropolis(obj, 0);
            }
            break;
        }

        accept = 0;
        if (p->owner == -1)
            accept = 1;
        else if (p->owner != id) {
            if (stamp > p->claim)
                accept = 1;
            else if (stamp == p->claim) {
                /* Equal timestamps favor the lower player index. */
                accept = (id < p->owner) ? type : accept;
            }
            if (accept)
                oClass1935ClearPlayerClaim_Metropolis(obj, 0);
        }

        player = D_002494A0[id];
        if (accept && player) {
            p->claim = stamp;
            p->timer = 0;
            p->owner = *(int *)(player + 9540);
            (*(SetState **)(player + 20))[13](player, 55, 1, 1, 1);
            obj->opacity = 255;

            if (player[6676]) {
                int cam = player[9417];

                cameraRequestScriptedMode_Metropolis(
                    cam, D_0024A040[cam], D_0024A040[cam] + 4, 3, 180, 0);
                cameraSetScriptedModeEndVector_Metropolis(
                    player[9417], D_00248680 + p->spawn * 128 + 112);
                cameraSetScriptedModeStartVector_Metropolis(
                    player[9417], D_00248680 + p->spawn * 128 + 48);
                cameraSetScriptedModeBlendParams_Metropolis(player[9417], p->blendA, p->blendB);
            }

            if (!p->toggle) {
                mobySetStateAndRememberPrevious_Metropolis(obj, 3, -1);
                if (!*(int *)(*(u8 **)(*(u8 **)(player + 9560) + 4) + 64))
                    mobySetStateAndRememberPrevious_Metropolis(obj, 4, -1);
            } else {
                mobySetStateAndRememberPrevious_Metropolis(obj, 3, -1);
            }

            p->angle = p->progress * (p->turns * 6.28318548f);
            p->elapsed = 0;
        } else {
            obj->opacity = 32;
        }
        break;
    }

    case 0:
        guberEventReadBytes_Metropolis(event, &progress, 4);
        guberEventReadBytes_Metropolis(event, &force, 4);
        guberEventReadBytes_Metropolis(event, &value, 4);
        guberEventReadBytes_Metropolis(event, &reset, 1);

        if (reset)
            oClass1935ClearPlayerClaim_Metropolis(obj, 0);
        if (p->time >= (int)(event->tick + (event->flags >> 13)))
            break;

        {
            u8 *current = 0;

            if (p->owner >= 0)
                current = D_002494A0[p->owner];
            if (force || !current || !current[6676])
                p->progress = progress;
        }
        p->time = event->tick + (event->flags >> 13);
        p->last = progress;
        if (p->progress == 0.f || p->progress == 1.f)
            p->value = value;

        if (p->toggle && force) {
            if (p->progress == 1.f)
                mobySetStateAndRememberPrevious_Metropolis(obj, 5, -1);
            else if (obj->state == 5)
                mobySetStateAndRememberPrevious_Metropolis(obj, 1, -1);
        }
        break;
    }
}
