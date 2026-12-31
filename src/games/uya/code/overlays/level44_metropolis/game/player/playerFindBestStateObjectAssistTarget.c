// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    Vector pad[14], origin;
    char pad1[6422];
    unsigned char space;
    char pad2[2489];
    float matrix[16];
} Player;

typedef struct {
    Vector pad, position;
    int pad1;
    unsigned char *info;
    char pad2[12];
    unsigned short flags;
    char pad3[170];
    Vector up;
} Target;

extern Target *D_0028EEE0[];
extern void matrixTranspose3x3To4x4_Metropolis(float *, float *);
extern float *mobyGetPVarStateObject_Metropolis(Target *);
extern float playerScoreAssistTargetTransformed_Metropolis(Player *, Target *, float *, float, float, float, int *, float *);
extern float playerScoreAssistTargetWorld_Metropolis(Player *, Target *, float, float, float, float, int *);
extern void vecNormalizeToLength_Metropolis(float *, const float *, float);
extern int vaCollLineFix_Metropolis(float *, float *, int, void *, int);

Target *playerFindBestStateObjectAssistTarget_Metropolis(
    Player *player, float range, float yaw, float a, float b, float *direction, int type, int check)
{
    float matrix[16] __attribute__((aligned(16)));
    Vector start, end;
    int reject;
    Target **entry, *target, *best = 0;
    float score, minimum = 100000000.0f;

    if (player->space)
        matrixTranspose3x3To4x4_Metropolis(matrix, player->matrix);

    for (entry = D_0028EEE0; (target = *entry); ++entry) {
        if (type != -1 && target->info[70] != type)
            continue;
        if (type == 5) {
            float *state = mobyGetPVarStateObject_Metropolis(target);
            if (!state || *state == 0.0f)
                continue;
        }
        if (!(target->flags & 0x1000))
            continue;

        if (player->space)
            score = playerScoreAssistTargetTransformed_Metropolis(player, target, direction,
                                                                      range, a, b, &reject, matrix);
        else
            score = playerScoreAssistTargetWorld_Metropolis(player, target, yaw, range, a, b, &reject);

        if (!reject && score < minimum) {
            if (check) {
                register UyaQuadword value __asm__("vf2");
                *(UyaQuadword *)start = *(UyaQuadword *)player->origin;
                vecNormalizeToLength_Metropolis(end, target->up, 1.0f);
                value = loadVector(end);
                __asm__ ("vadd.xyz %0,%0,%1" : "+j"(value) : "j"(loadVector(target->position)));
                storeVector(end, value);
                if (vaCollLineFix_Metropolis(start, end, 2, 0, 0))
                    continue;
            }
            minimum = score;
            best = target;
        }
    }
    return best;
}
