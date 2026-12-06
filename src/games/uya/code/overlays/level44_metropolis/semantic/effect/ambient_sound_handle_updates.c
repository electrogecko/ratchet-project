/* Ambient sound handle lifecycle helpers.
 * Task 13 semantic reconstruction -- not linked.
 */

extern float DAT_00249fc0[4];
extern int DAT_0024a490;
extern unsigned char *DAT_002481ec;

extern float vecDistance_Metropolis(const float *a, const float *b);
extern int vaFastDecTimeInt_Metropolis(int *timer);
extern int randomIntMod_Metropolis(int modulus);
extern int soundPlayAttachedToMoby_Metropolis(
    int soundId, int flags, void *moby, int options);
extern void soundStopHandle_Metropolis(int handle);

#define AMBIENT_SLOT_STRIDE       0x80
#define AMBIENT_SLOT_ACTIVE_BASE  ((unsigned char *)0x001FE270)
#define AMBIENT_SLOT_POS_BASE     ((float *)0x001FE280)
#define AMBIENT_SLOT_OWNER_BASE   ((void **)0x001FE2A0)

static int ambientSoundHandleIsLive(int handle, void *owner)
{
    int offset = handle * AMBIENT_SLOT_STRIDE;

    return *(void **)((unsigned char *)AMBIENT_SLOT_OWNER_BASE + offset) == owner
        && *(unsigned char *)(AMBIENT_SLOT_ACTIVE_BASE + offset) != 0;
}

/* ambientSoundUpdateProximityHandle  96 instructions
 * contract : (void *ambientMoby) -> current status/handle result
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : sound ID, random delay range, and stored handle are trusted; a
 *            positive max with max==min reaches randomIntMod(0) in retail
 *
 * Starts a configured ambient sound while the listener is inside radius, using a
 * one-unit outer hysteresis band before stopping it.  A live in-range slot returns
 * its active byte rather than the handle.  A negative sound ID is returned as-is,
 * disabled configuration returns zero, and every outside-radius path returns -1.
 * The restart timer is decremented before play and reset to a random whole-second
 * delay converted to ticks by an unconditional truncation.
 */
int ambientSoundUpdateProximityHandle_Metropolis(void *ambientMoby)
{
    unsigned char *moby = (unsigned char *)ambientMoby;
    int *config = *(int **)(moby + 0x08);
    int soundId;
    float distance;
    float radius;

    if (config[5] == 0) {
        return 0;
    }

    soundId = config[0];
    if (soundId < 0) {
        return soundId;
    }

    distance = vecDistance_Metropolis(DAT_00249fc0,
                                       (const float *)(moby + 0x40));
    radius = *(float *)(moby + 0x0C);

    if (distance < radius) {
        int flags = 0;
        int handle = config[4];

        if (DAT_002481ec[soundId * 0x20 + 0x18] != 0) {
            flags = 4;
        }
        if (ambientSoundHandleIsLive(handle, ambientMoby)) {
            return AMBIENT_SLOT_ACTIVE_BASE[handle * AMBIENT_SLOT_STRIDE];
        }

        if (vaFastDecTimeInt_Metropolis(&config[3]) == 0) {
            return 0;
        }

        handle = soundPlayAttachedToMoby_Metropolis(
            soundId, flags, ambientMoby, 0x400);
        config[4] = handle;

        if (config[2] > 0) {
            int seconds = config[1]
                        + randomIntMod_Metropolis(config[2] - config[1]);
            config[3] = (int)((float)seconds * 60.0f);
        }
        return handle;
    }

    if (radius + 1.0f < distance) {
        int handle = config[4];

        if (handle != -1 && ambientSoundHandleIsLive(handle, ambientMoby)) {
            soundStopHandle_Metropolis(handle);
        }
        config[4] = -1;
    }
    return -1;
}

/* ambientUpdateGlobalLoopHandle  49 instructions
 * contract : synchronize one global-gated loop and its listener position
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * hand_reason: NO -- retail copies the listener vector with one aligned lq/sq pair
 * risks    : any non--1 handle is indexed before validation, preserving retail's
 *            possible out-of-range slot write when configuration is corrupt
 *
 * A non--1 handle first receives the current listener position even if its slot is
 * stale.  When the global gate closes, only a live owned slot is stopped and
 * cleared; a stale handle remains untouched.  When the gate opens, any non-live
 * slot is replaced with a new attached sound using flags 0x15 and options 0x400.
 */
void ambientUpdateGlobalLoopHandle_Metropolis(void *ambientMoby)
{
    unsigned char *moby = (unsigned char *)ambientMoby;
    int *config = *(int **)(moby + 0x08);
    int handle = config[1];
    int live;

    if (handle != -1) {
        float *slotPosition = (float *)((unsigned char *)AMBIENT_SLOT_POS_BASE
                                      + handle * AMBIENT_SLOT_STRIDE);

        slotPosition[0] = DAT_00249fc0[0];
        slotPosition[1] = DAT_00249fc0[1];
        slotPosition[2] = DAT_00249fc0[2];
        slotPosition[3] = DAT_00249fc0[3];
    }

    live = ambientSoundHandleIsLive(handle, ambientMoby);
    if (DAT_0024a490 == 0) {
        if (live) {
            soundStopHandle_Metropolis(handle);
            config[1] = -1;
        }
    } else if (!live) {
        config[1] = soundPlayAttachedToMoby_Metropolis(
            config[0], 0x15, ambientMoby, 0x400);
    }
}

#undef AMBIENT_SLOT_STRIDE
#undef AMBIENT_SLOT_ACTIVE_BASE
#undef AMBIENT_SLOT_POS_BASE
#undef AMBIENT_SLOT_OWNER_BASE
