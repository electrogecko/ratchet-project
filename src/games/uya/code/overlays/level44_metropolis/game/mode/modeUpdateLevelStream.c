typedef unsigned char u8;

typedef struct { // 0x68
    /* 0x00 */ int phase;
    /* 0x04 */ int pad[23];
    /* 0x60 */ int count;
    /* 0x64 */ u8 done;
} Queue;

typedef struct { // 0x08
    /* 0x00 */ int data;
    /* 0x04 */ int size;
} Entry;

typedef struct { // 0x208
    /* 0x00 */ int pad;
    /* 0x04 */ int base;
    /* 0x08 */ Entry entries[64];
} Directory;

extern Queue D_0025B7C0;
extern Directory D_001F0B80;
extern int D_0025B940[], D_001A4560[], D_00259180[], D_00240474;
extern int D_00249134, D_00249130, D_0024913C, D_00249140, D_00249158, D_002405E8;
extern Entry *D_00249138;
extern long D_0025A080[];
extern u8 D_001A5990[], D_00241264[], D_00194F40[];
extern int D_001D4BE0, D_001D4D58;
extern unsigned func_004BFB60(unsigned, unsigned);
extern void levelStreamQueueFlushAndInit_Metropolis(Queue *);
extern void vaModePopStackedChange_Metropolis(int, int);
extern void gfxWaitFrameDmaMask_Metropolis(int);
extern void fontRefreshGsTextureCache_Metropolis(void);
extern void gfxFlushFrameDmaBuffer_Metropolis(void);
extern void func_1264E0(int);
extern void soundResetRuntimeState_Metropolis(void);
extern void vaStopTrackFunc_Metropolis(void);
extern void func_194B28(int);
extern void uiMenuUpdateTransitionState_Metropolis(void);
extern void streamDiscReadStart_Metropolis(int, int, int, u8 *);
extern void levelSetupStreamingCopyBuffers_Metropolis(int, int, int, int);
extern int levelRunStreamCopyTransaction_Metropolis(int, int, unsigned (*)(unsigned, unsigned), int, int);
extern int levelStreamNormalizeLevelIndex_Metropolis(int);
extern void levelStreamQueuePop_Metropolis(Queue *, int *, int *);
extern void metropolisRecoveredDirectCall_0013a9d8(void *);
extern void func_1331A0(int, int);
extern void ResetTieLightingCache_Metropolis(void);
extern void gfxResetFrameDmaDoubleBuffer_Metropolis(void);
extern void vaModeRequestChange_Metropolis(int, int, int, int, int);

void modeUpdateLevelStream_Metropolis(void)
{
    int src, dst;
    int value, command;
    u8 args[16];
    int scratch, result;
    int done;
    int *state;

    if (!D_00249134) {
        levelStreamQueueFlushAndInit_Metropolis(&D_0025B7C0);
        vaModePopStackedChange_Metropolis(0, 0);
        return;
    }

    src = D_0025B940[3];
    dst = D_0025B940[5];
    scratch = dst + 0xf8000;
    gfxWaitFrameDmaMask_Metropolis(1);
    D_001D4BE0 = D_00240474;
    fontRefreshGsTextureCache_Metropolis();
    gfxFlushFrameDmaBuffer_Metropolis();
    gfxWaitFrameDmaMask_Metropolis(1);
    func_1264E0(0);
    soundResetRuntimeState_Metropolis();
    vaStopTrackFunc_Metropolis();
    func_194B28(0);

    while (D_001A4560[87] >= 3 || D_001A4560[89] >= 0)
        uiMenuUpdateTransitionState_Metropolis();

    command = -1;
    value = 0;
    done = 0;

    do {
        /* Read the optional 16-sector entry beyond the copy buffer. */
        state = D_00259180;
        if (D_00249138 && D_00249138->data) {
            register int code __asm__("$2") = 100;
            __asm__ ("" : "+r"(code));
            args[0] = code;
            args[1] = D_00241264[0];
            args[2] = 0;
            func_194B28(0);
            streamDiscReadStart_Metropolis(D_00249138->data + D_001F0B80.base, 16, scratch, args);
            func_194B28(0);
            state[19] = scratch;
        } else {
            state[19] = 0;
        }

        state[13] = 0;
        levelSetupStreamingCopyBuffers_Metropolis(src, D_00249158 * 2, dst, 0xf8000);
        result = levelRunStreamCopyTransaction_Metropolis(D_00249130, D_00249134,
            func_004BFB60, D_0024913C, D_00249140);
        {
            Queue *queue = &D_0025B7C0;
            if ((result ^ 1) == 0)
                queue->done = 1;
            if (result && !(D_001D4D58 & 64)) {
                queue->done = 1;
                levelStreamQueueFlushAndInit_Metropolis(queue);
            }
        }

        /* Automatic phases take precedence over queued commands. */
        if (D_0025B7C0.phase) {
            int level;
            register int i __asm__("$5");

            D_0025B7C0.phase++;
            if (D_0025B7C0.phase + D_001A5990[173] >= 4)
                D_0025B7C0.phase = 1;
            if (D_0025B7C0.phase == 2) {
                D_001D4D58 = 0;
                if (D_001A5990[173]) {
                    D_00249140 = 0;
                    level = 29;
                } else {
                    D_00249140 = 1;
                    level = 31;
                }
            } else if (D_0025B7C0.phase == 3) {
                D_00249140 = 1;
                level = 30;
                D_001D4D58 = 0;
            } else {
                D_00249140 = 0;
                level = 0;
                D_002405E8 = 1;
            }
            i = levelStreamNormalizeLevelIndex_Metropolis(level);
            D_00249138 = &D_001F0B80.entries[i * 2];
            D_00249130 = D_001F0B80.entries[i * 2 + 1].data + D_001F0B80.base;
            {
                int size = D_001F0B80.entries[i * 2 + 1].size;

                __asm__ ("" : : "r"(size));
                D_00249134 = size;
            }
        } else if (!D_0025B7C0.count) {
            done = 1;
        } else {
            levelStreamQueuePop_Metropolis(&D_0025B7C0, &value, &command);
            if (!command) {
                register int i __asm__("$5");
                D_00249140 = value == 31;
                i = levelStreamNormalizeLevelIndex_Metropolis(value);
                D_00249138 = &D_001F0B80.entries[i * 2];
                D_00249130 = D_001F0B80.entries[i * 2 + 1].data + D_001F0B80.base;
                D_00249134 = D_001F0B80.entries[i * 2 + 1].size;
            } else if ((command ^ 1) == 0)
                done = 1;
        }
    } while (!done);

    func_194B28(0);
    metropolisRecoveredDirectCall_0013a9d8(D_00194F40);

    func_1331A0(0, 0);
    ResetTieLightingCache_Metropolis();
    D_0025A080[4] = 0;
    gfxResetFrameDmaDoubleBuffer_Metropolis();

    if (!result && command == 1)
        vaModeRequestChange_Metropolis(2, 2, value, 0, 0);
    else
        vaModePopStackedChange_Metropolis(0, 0);
}
