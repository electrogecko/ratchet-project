#include "metropolis_quadword.h"

typedef unsigned char u8;
typedef union { float v[4]; UyaQuadword q; } Vector;

typedef struct {
    UyaQuadword home;
    int carrier;
    short team;
    u8 gap[6];
    int time;
    UyaQuadword angles;
} Flag;

typedef struct {
    u8 pad[72];
    u8 scores[8];
    u8 returns[8];
    u8 gap[440];
    int *totals;
} Stats;

extern Stats D_0034F2E0;
extern u8 *D_002494A0[8];
extern int D_001A5F78[], *D_002412A0;
extern void guberEventReadBytes_Metropolis(void *, void *, int);
extern void mobySetStateAndRememberPrevious_Metropolis(u8 *, int, int);
extern void playerClearCarriedFlagReferenceAndMarkRosterDirty_Metropolis(u8 *, int);
extern void matrixFromEuler3x3_Metropolis(u8 *, float *);
extern float vecLength_Metropolis(u8 *);
extern void vaSoundPlayByOClassFunc_Metropolis(int, int, u8 *, int);
extern void uiShowPopupMessage_Metropolis(int, int, int);

void vaFlagHandleGuberEvent_Metropolis(u8 *moby, unsigned *event)
{
    int message = -1, sound = -1;
    Flag *flag = *(Flag **)(moby + 104);
    struct { u8 score, id; } info;
    Vector position, rotation;
    int index;
    int i;

    switch (*event & 15) {
    case 0: {
        u8 *player;

        guberEventReadBytes_Metropolis(event, &index, 4);
        mobySetStateAndRememberPrevious_Metropolis(moby, 2, -1);
        flag->carrier = index;
        player = D_002494A0[index];
        if (player) {
            player[6670] = 1;
            *(u8 **)(player + 9500) = moby;
        }
        message = flag->team == 0 ? 5138 : 5137;
        sound = 0;
        break;
    }
    case 1: {
        u8 *player;

        guberEventReadBytes_Metropolis(event, &info.score, 1);
        guberEventReadBytes_Metropolis(event, &info.id, 1);
        *(UyaQuadword *)(moby + 16) = flag->home;
        *(UyaQuadword *)(moby + 240) = flag->angles;
        if (flag->carrier >= 0 && (player = D_002494A0[flag->carrier]))
            playerClearCarriedFlagReferenceAndMarkRosterDirty_Metropolis(player, 1);
        flag->carrier = -1;

        /* Keep the byte mask at each stat lookup after the sentinel test. */
        if (info.score) {
            int key = info.id;

            __asm__ ("" : "+r"(key));
            sound = 3;
            if (key != 255 && D_0034F2E0.scores[key & 255] < 254)
                D_0034F2E0.scores[key & 255]++;
            if (flag->team == 0) {
                message = 5077;
                D_0034F2E0.totals[3]++;
            } else {
                message = 5078;
                D_0034F2E0.totals[2]++;
            }
        } else {
            int key = info.id;

            __asm__ ("" : "+r"(key));
            if (key != 255) {
                sound = 2;
                if (D_0034F2E0.returns[key & 255] < 254)
                    D_0034F2E0.returns[key & 255]++;
            }
            message = flag->team == 0 ? 5141 : 5142;
        }

        position.q = flag->angles;
        position.v[1] += -1.57079632679f;
        matrixFromEuler3x3_Metropolis(moby + 192, position.v);
        flag->time = D_001A5F78[0];
        mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
        break;
    }
    case 2: {
        u8 *player;
        int reset = 1;

        guberEventReadBytes_Metropolis(event, &position, 16);
        sound = 1;
        mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
        *(UyaQuadword *)(moby + 16) = position.q;
        if (flag->carrier >= 0 && (player = D_002494A0[flag->carrier])) {
            playerClearCarriedFlagReferenceAndMarkRosterDirty_Metropolis(player, 1);
            if (vecLength_Metropolis(*(u8 **)(player + 9508) + 192) > .99f &&
                vecLength_Metropolis(*(u8 **)(player + 9508) + 208) > .99f) {
                /* The drop swaps the first and last axes of the carrier basis. */
                reset = 0;
                *(UyaQuadword *)(moby + 192) = *(UyaQuadword *)(*(u8 **)(player + 9508) + 224);
                *(UyaQuadword *)(moby + 208) = *(UyaQuadword *)(*(u8 **)(player + 9508) + 208);
                *(UyaQuadword *)(moby + 224) = *(UyaQuadword *)(*(u8 **)(player + 9508) + 192);
            }
        }
        message = flag->team == 0 ? 5140 : 5139;
        if (reset) {
            rotation.q = flag->angles;
            rotation.v[1] += -1.57079632679f;
            matrixFromEuler3x3_Metropolis(moby + 192, rotation.v);
        }
        {
            int now = D_001A5F78[0];

            flag->carrier = -1;
            flag->time = now;
        }
        break;
    }
    }

    if (sound >= 0)
        vaSoundPlayByOClassFunc_Metropolis(sound, 272, moby, 7215);
    if (message >= 0) {
        for (i = 0; i < *D_002412A0; i++)
            uiShowPopupMessage_Metropolis(message, -1, i);
    }
}
