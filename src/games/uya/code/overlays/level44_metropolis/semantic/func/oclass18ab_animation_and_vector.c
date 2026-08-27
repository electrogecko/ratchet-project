/* oClass 0x18ab owner animation synchronization and facing-scaled vectors
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char g_obfStoreA[]; /* 0x3b6fe0, stride 255 */
extern unsigned char *vaGuberGetObjectByUID_Metropolis(int uid);
extern void mobyAnimRefreshFramePointers_Metropolis(Moby *moby);
extern void mobyAnimBlendToSequence_Metropolis(
    Moby *moby, int sequence, int mode, int blendTicks);
extern float vaFastArcTan_Metropolis(float y, float x);
extern float angleAbsDelta_Metropolis(float angle, float target);
extern float vecLength_Metropolis(const float *vector);
extern void vecNormalizeToLength_Metropolis(
    float length, float *out, const float *in);

static unsigned int oClass18abDecodeStoreA5(const unsigned char *field)
{
    unsigned char bytes[8];
    unsigned int marker = *field;
    unsigned int address;
    unsigned int row;
    unsigned int key;
    int i;

    if (marker == 0)
        return 0;

    address = (unsigned int)(unsigned long)field;
    row = (address - marker) & 7u;
    for (i = 0; i < 8; ++i) {
        bytes[i] = g_obfStoreA[
            ((row + (unsigned int)i * 5u) & 7u) * 255u + marker + 1u];
    }
    key = *(unsigned int *)&bytes[0] ^ address;
    return *(unsigned int *)&bytes[4] ^ key;
}

/* oClass18abSyncAnimationFromOwnerState_Metropolis  96 instructions
 * contract : mirror two special owner animation sequences while guarded player
 *            state is 0x37, otherwise blend an active special sequence to idle
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : player +0x19e4 uses Store A, stride 255, step five, no divide;
 *            ASCII bytes '0'/'1' select sequences 19/18
 *
 * ## SYNCHRONIZES SPECIAL 0X18AB ANIMATION FROM ITS OWNER PLAYER
 */
void oClass18abSyncAnimationFromOwnerState_Metropolis(Moby *moby)
{
    unsigned char *player = vaGuberGetObjectByUID_Metropolis(
        (int)(unsigned long)moby->guberMoby);
    unsigned char *mobyBytes = (unsigned char *)moby;

    if (player == 0)
        return;

    if (oClass18abDecodeStoreA5(player + 0x19e4) == 0x37) {
        unsigned char *ownerMoby = *(unsigned char **)(player + 0x2524);
        int sequence = 11;

        if (ownerMoby[0x43] == (unsigned char)'0')
            sequence = 19;
        if (ownerMoby[0x43] == (unsigned char)'1')
            sequence = 18;

        if ((unsigned int)(sequence - 18) < 2u) {
            mobyBytes[0x43] = (unsigned char)sequence;
            mobyBytes[0x42] = (unsigned char)sequence;
            *(float *)(mobyBytes + 0x44) = *(float *)(ownerMoby + 0x44);
            mobyBytes[0x40] = ownerMoby[0x40];
            mobyBytes[0x41] = ownerMoby[0x41];
            if (ownerMoby[0x42] != ownerMoby[0x43])
                mobyBytes[0x40] = ownerMoby[0x41];
            mobyAnimRefreshFramePointers_Metropolis(moby);
        } else {
            mobyAnimBlendToSequence_Metropolis(moby, sequence, 0, 7);
        }
    } else if (mobyBytes[0x43] == 11 ||
               mobyBytes[0x43] == 19 ||
               mobyBytes[0x43] == 18) {
        mobyAnimBlendToSequence_Metropolis(moby, 1, 0, 17);
    }
}

/* oClass18abScaleVectorByOwnerFacing_Metropolis  47 instructions
 * contract : preserve vector direction while reducing magnitude from 100% to
 *            70% as its heading diverges up to 105 degrees from owner facing
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : vaFastArcTan consumes both x/y lanes in f12/f13; Ghidra showed
 *            only x, and zero-length behavior is delegated to normalization
 *
 * ## SCALES A VECTOR BY ITS ANGULAR AGREEMENT WITH OWNER FACING
 */
void oClass18abScaleVectorByOwnerFacing_Metropolis(
    const void *ownerMemory, float *vector)
{
    const unsigned char *owner = (const unsigned char *)ownerMemory;
    const float maximumDelta = 1.8325957f;
    float vectorAngle = vaFastArcTan_Metropolis(vector[0], vector[1]);
    float delta = angleAbsDelta_Metropolis(
        *(const float *)(owner + 0xb8), vectorAngle);
    float length;
    float scale;

    if (delta > maximumDelta)
        delta = maximumDelta;
    length = vecLength_Metropolis(vector);
    scale = ((maximumDelta - delta) / maximumDelta) * 0.3f + 0.7f;
    vecNormalizeToLength_Metropolis(length * scale, vector, vector);
}
