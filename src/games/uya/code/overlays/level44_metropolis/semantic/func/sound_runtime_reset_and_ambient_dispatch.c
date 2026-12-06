/* Sound runtime reset and ambient-dispatch helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef void (*SoundRuntimeCallback_Metropolis)(void *record);

extern unsigned char g_soundHandleRecords_Metropolis[];      /* 0x1fe1a0 */
extern unsigned char D_1FE1F0[];
extern unsigned char D_2B5560[];
extern int D_001D86FC;
extern void func_194760(void);
extern int func_193680(void);
extern void func_193EE0(void);
extern void func_139E08(int mode);
extern void soundUpdateAmbientEmitterRecord_Metropolis(void *record);
extern void soundClearAmbientEmitterRecords_Metropolis(void);

/* soundUpdateAmbientEmitterRecords_Metropolis  42 instructions
 * contract : run live runtime callbacks, then update every active ambient record
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : callback count and table base are live; callbacks can extend/alter this pass
 *
 * ## DISPATCHES 0X90-BYTE RUNTIME RECORDS THEN TWELVE AMBIENT SLOTS
 */
void soundUpdateAmbientEmitterRecords_Metropolis(void)
{
    int index = 0;

    while (index < *(int *)(g_soundHandleRecords_Metropolis + 0xB8)) {
        unsigned char *table =
            *(unsigned char **)(g_soundHandleRecords_Metropolis + 0xBC);
        unsigned char *record = table + index * 0x90;
        SoundRuntimeCallback_Metropolis callback =
            *(SoundRuntimeCallback_Metropolis *)(record + 4);
        if (callback != 0)
            callback(record);
        ++index;
    }

    for (index = 0; index < 12; ++index) {
        unsigned char *record = D_2B5560 + index * 0x60;
        if (record[0] != 0)
            soundUpdateAmbientEmitterRecord_Metropolis(record);
    }
}

/* soundResetRuntimeState_Metropolis  48 instructions
 * contract : stop backend work, drain for at most 180 polls, and clear runtime tables
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : retail clears the 0x40-byte state block with four explicit EE qword stores
 *
 * ## SHUTS DOWN AND REINITIALIZES SOUND RUNTIME/AMBIENT STATE
 */
void soundResetRuntimeState_Metropolis(void)
{
    int index;

    func_194760();
    func_193680();
    func_193EE0();

    D_001D86FC = 180;
    while (func_193680() != 0) {
        func_139E08(0);
        if (D_001D86FC == 0)
            break;
        --D_001D86FC;
    }

    for (index = 0; index < 0x40; ++index)
        D_1FE1F0[index] = 0;
    *(unsigned int *)(g_soundHandleRecords_Metropolis + 0x48) = 0;
    for (index = 0; index < 52; ++index) {
        unsigned char *record =
            g_soundHandleRecords_Metropolis + index * 0x80;
        *(unsigned int *)(record + 0xC0) = 0;
        record[0xD0] = 0;
    }
    soundClearAmbientEmitterRecords_Metropolis();
}
