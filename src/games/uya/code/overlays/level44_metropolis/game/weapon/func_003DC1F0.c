// shelf-compile-profile: g8_opt_stack_shotowner_ps2eeas_g8

typedef unsigned char u8;

typedef struct { // 0x80
    /* 0x00 */ u8 pad[92];
    /* 0x5c */ int time;
    /* 0x60 */ u8 pad2[28];
    /* 0x7c */ short owner;
    /* 0x7e */ short id;
} Shot;

typedef struct { // 0x100
    /* 0x00 */ u8 pad[32];
    /* 0x20 */ u8 state;
    /* 0x21 */ u8 pad2[71];
    /* 0x68 */ Shot *shot;
    /* 0x6c */ u8 pad3[148];
} Moby;

typedef struct { // 0x44f4
    /* 0x0000 */ u8 pad[6676];
    /* 0x1a14 */ u8 active;
    /* 0x1a15 */ u8 pad2[2863];
    /* 0x2544 */ int index;
    /* 0x2548 */ u8 pad3[8101];
    /* 0x44ed */ u8 cycle;
    /* 0x44ee */ u8 phase;
    /* 0x44ef */ u8 pad4[3];
    /* 0x44f2 */ short counter;
} Player;

typedef struct { // 0x10
    /* 0x00 */ u8 pad[3];
    /* 0x03 */ u8 type;
    /* 0x04 */ int unused;
    /* 0x08 */ int packed;
    /* 0x0c */ float replace;
} Event;

extern short D_002901F8[][64];
extern Moby *D_002485DC;

void func_003DC1F0(Moby *obj, Event *event)
{
    Player *player = *(Player **)((u8 *)obj->shot + 44);

    if (player && player->active) {
        int phase = player->phase;
        int cycle = player->cycle;

        if (phase == 3)
            cycle += 2;
        else
            ++cycle;
        phase = (phase + 1) % 4;
        cycle %= 256;

        if (event->type == 8) {
            int i, count = 0;
            Moby *oldest = 0;
            int earliest = 0;

            event->packed = (player->counter << 16) | (cycle << 8) | phase;
            player->counter++;
            player->counter %= 8192;

            for (i = 1; i <= D_002901F8[player->index][0]; ++i) {
                Moby *m = &D_002485DC[D_002901F8[player->index][i]];
                int current;

                /* Keep the owner lookup at the object check. */
                __asm__ ("" : "+r"(player));
                current = player->index;
                if (m && m->state != 254 && m->state != 253) {
                    Shot *shot = m->shot;
                    if (shot && shot->owner == current) {
                        if (!oldest || shot->time < earliest) {
                            oldest = m;
                            earliest = shot->time;
                        }
                        ++count;
                    }
                }
            }

            if (count >= 8)
                event->replace = oldest->shot->id;
            else
                event->replace = -1.0f;
        }
    }
}
