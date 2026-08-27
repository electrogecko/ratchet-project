/* Weapon-pickup particle creation and refresh
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct FuncPickupParticle {
    unsigned char pad00[4];
    unsigned int color;
    unsigned char age;
    unsigned char pad09[3];
    float lifetime;
    unsigned char position[16];
    unsigned char pad20[8];
    float scale;
    float verticalSpeed;
} FuncPickupParticle;

typedef struct FuncPickupQword {
    unsigned int word[4];
} FuncPickupQword;

extern FuncPickupParticle *vaPartType3eSpawnFollowOffsetFade_Metropolis(
    const void *position, int owner, int enabled, int unused);

/* func_003D0170  50 instructions
 * contract : (pickup moby, position qword, slot index) -> create or refresh particle
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : private-data and slot index are unchecked; age addition wraps as a byte
 *
 * ## CREATES ONE OF FOUR PICKUP PARTICLES OR REFRESHES ITS POSITION AND AGE
 *
 * The pickup's private block at +0x68 owns particle pointers from +0x30. An
 * empty slot spawns type 0x3e at the supplied position and initializes its
 * scale, vertical speed, lifetime, and color. An occupied slot receives the
 * full position qword and advances its byte-sized age by four.
 */
void func_003D0170(unsigned char *pickup, const unsigned char position[16], int slotIndex)
{
    unsigned char *privateData = *(unsigned char **)(pickup + 0x68);
    FuncPickupParticle **slot =
        (FuncPickupParticle **)(privateData + 0x30 + slotIndex * 4);

    if (*slot == 0) {
        FuncPickupParticle *particle =
            vaPartType3eSpawnFollowOffsetFade_Metropolis(position, 0, 1, 0);
        *slot = particle;
        if (particle != 0) {
            particle->verticalSpeed = 0.0f;
            particle->scale = 0.25f;
            particle->lifetime = 60000.0f;
            particle->color = privateData[0x43] ? 0x7F003F7Fu : 0x7F7F4040u;
        }
    } else {
        *(FuncPickupQword *)((*slot)->position) = *(const FuncPickupQword *)position;
        (*slot)->age = (unsigned char)((*slot)->age + 4);
    }
}
