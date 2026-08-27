/* Runtime-package installation, relocation, and animation publication
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned int g_levelMemoryLayout_Metropolis[];                 /* 0x25b940 */
extern unsigned int *g_levelInstallSource_Metropolis;                 /* 0x240410 */
extern int g_gfxFrameConfiguration_Metropolis;                        /* 0x24145c */
extern unsigned char g_gfxFrameConfigurationTable_Metropolis[];       /* 0x214450 */
extern unsigned char g_levelHudGsStateCopy_Metropolis[16];             /* 0x248460 */
extern unsigned long long g_levelFrameTexGsState_Metropolis[3];       /* 0x248470 */
extern unsigned long long g_levelFrameTexGsStateAlt_Metropolis[3];    /* 0x248488 */
extern int g_renderScreenBaseX_Metropolis;                            /* 0x1fc604 */
extern int g_renderScreenBaseY_Metropolis;                            /* 0x1fc5f0 */
extern int g_levelInstallRegionMask_Metropolis;                       /* 0x264e80 */
extern unsigned char *g_levelRuntimePackageBankBase_Metropolis;       /* 0x25b96c */
extern int g_levelPackageTable0Count_Metropolis;                      /* 0x249028 */
extern unsigned char *g_levelPackageTable0_Metropolis[];              /* 0x2b5e00 */
extern int g_levelResourceBankCount_Metropolis;                       /* 0x249dcc */
extern unsigned char *g_levelResourceBankRuntimePtrs_Metropolis[];    /* 0x270af0 */
extern int g_levelPackageTable2Count_Metropolis;                      /* 0x2490a8 */
extern unsigned char *g_levelPackageTable2_Metropolis[];              /* 0x2bd700 */
extern int g_levelPackageTable3Count_Metropolis;                      /* 0x248f8c */
extern unsigned char *g_levelPackageTable3_Metropolis[];              /* 0x2b4360 */
extern void *g_levelTerrainPayload_Metropolis;                         /* 0x25b95c */
extern void *g_levelTerrainPayloadMirror_Metropolis;                   /* 0x264e88 */
extern unsigned char *g_levelCollisionPayload_Metropolis;             /* 0x25b960 */
extern unsigned char *g_collisionCellIndexBase_Metropolis;
extern void *g_levelViewGeometry_Metropolis;                           /* 0x25b964 */
extern int g_levelViewGeometryState_Metropolis;                        /* 0x248fa0 */
extern unsigned char *g_levelRuntimeObjectPayload_Metropolis;          /* 0x25b968 */
extern unsigned char *g_levelRuntimeObjectPayloadMirror_Metropolis;    /* 0x264e84 */
extern void *g_mobyClassByMClass_Metropolis[];                         /* 0x27de00 */
extern unsigned char g_mobyMClassByOClass_Metropolis[];                /* 0x27e850 */
extern short g_mobyLoadedOClassByMClass_Metropolis[];                  /* 0x27e670 */
extern int g_mobyClassResourcePageByMClass_Metropolis[];               /* 0x2712f0 */
extern void **g_levelMobyClassTableMirror_Metropolis;                  /* 0x25b978 */
extern int g_networkIntegrityChallengeState_Metropolis;                /* 0x28fd20 */
extern void *g_levelRegionRecords_Metropolis;                          /* 0x2b6c00 */
extern void *g_levelRegionRecordsMirror_Metropolis;                    /* 0x25b97c */
extern void *g_levelWorldClassRecords_Metropolis[];                    /* 0x2b31e0 */
extern void *g_levelWorldClassRecordsMirror_Metropolis;                /* 0x25b980 */
extern unsigned char *g_levelRuntimeResourceBase_Metropolis;           /* 0x248084 */
extern unsigned char *g_levelRuntimeResourceBaseMirror_Metropolis;     /* 0x25b974 */
extern unsigned char g_levelCachedHeaderVectors_Metropolis[64];        /* 0x2484a0 */
extern int g_levelCachedHeaderVectorTail_Metropolis;                   /* 0x2484e0 */
extern unsigned char *g_levelRuntimeOptionalA_Metropolis;              /* 0x248204 */
extern unsigned char *g_levelRuntimeOptionalB_Metropolis;              /* 0x248208 */
extern unsigned char *g_levelRuntimeOptionalC_Metropolis;              /* 0x24820c */
extern int g_levelRuntimeRelocRecordCount_Metropolis;                  /* 0x242a9c */
extern int *g_levelRuntimeRelocRecords_Metropolis;                      /* 0x24830c */
extern unsigned char *g_levelTextureDictionaryPayload_Metropolis;      /* 0x25b970 */
extern int g_levelResourceBankExpectedCount_Metropolis;                /* 0x249024 */
extern int g_levelResourceBankCopyCount_Metropolis;                    /* 0x264e98 */
extern void *g_levelResourceBankCopy_Metropolis;                       /* 0x264e90 */
extern void *g_levelResourceBankCopyTail_Metropolis;                   /* 0x264e94 */
extern int g_levelAnimationRecordCount_Metropolis;                     /* 0x2481e8 */
extern unsigned char *g_levelAnimationRecords_Metropolis;              /* 0x2481ec */
extern unsigned char *g_levelRuntimePayloadEnd_Metropolis;             /* layout +0x48 */
extern int g_levelPostInstallRegionState_Metropolis;                   /* 0x264e8c */
extern int g_levelPostInstallValue_Metropolis;                         /* layout +0x68 */
extern int g_levelRuntimeWord2482a0_Metropolis;
extern int g_levelRuntimeWord249160_Metropolis;

extern void levelLoadCopyHudTexturePayloads_Metropolis(int, int);
extern void gfxResetTerrainPlayerTransforms_Metropolis(void);
extern void memCopyBlock16_Metropolis(void *, const void *, int);
extern void memCopy_Metropolis(void *, const void *, int);
extern void levelLoadUploadTexturePages_Metropolis(void *, int, int, void *);
extern void func_0x001264e0(int);
extern int assetDecompressWadPayload_Metropolis(void *, void *);
extern void levelLoadRelocateTerrainPackets_Metropolis(void *, void *);
extern void levelLoadRelocateViewGeometry_Metropolis(void *);
extern void metropolisRecoveredDirectCall_00461540(void *);
extern void mobyRegisterClassRecord_Metropolis(void *, void *, void *, int);
extern void levelLoadSortRuntimePackageRegionGapsNoop_Metropolis(void *, int, void *);
extern void networkIntegrityInitChallengeTables_Metropolis(void);
extern void metropolisRecoveredDirectCall_00460908(void *, void *, void *, int);
extern void metropolisRecoveredDirectCall_00461778(void *, int);
extern void levelLoadRegisterWorldClassRecord_Metropolis(void *, void *, const unsigned char *, const short *, int);
extern void levelLoadBuildFrameTexTable_Metropolis(void *, int);
extern void levelLoadCacheHeaderVectors_Metropolis(void *);
extern void levelLoadRelocateTextureDictionary_Metropolis(void *, void *, void *, int);
extern int levelLoadIngestRuntimePackage_Metropolis(int);
extern void levelTerrainApplyRegionRemap_Metropolis(void);
extern void levelRegionApplyVisibilityFilter_Metropolis(int);
extern void renderToggleRecordFlag8_Metropolis(int);

static int levelInstallPlzcw(unsigned int value)
{
    unsigned int bits = (value & 0x80000000U) ? ~value : value;
    int count = 0;
    int bit;
    for (bit = 31; bit >= 0 && ((bits >> bit) & 1) == 0; --bit)
        ++count;
    return count - 1;
}

static void levelInstallRelocateBankTable(
    unsigned char *header, unsigned char *runtimeBase,
    int countIndex, int offsetIndex, int *publishedCount,
    unsigned char **dest)
{
    int count = ((int *)header)[countIndex];
    int *entry = (int *)(header + ((int *)header)[offsetIndex]);
    int i;
    *publishedCount = count;
    for (i = 0; i < count; ++i, entry += 4) {
        int pageShift = 30 - levelInstallPlzcw(
            (unsigned int)*(unsigned short *)(entry + 1));
        dest[i] = runtimeBase + entry[0] +
            (int)((unsigned int)pageShift << 28);
    }
}

static unsigned char *levelInstallAlign64(unsigned char *p)
{
    return (unsigned char *)(((unsigned int)p + 0x3F) & 0xFFFFFFC0U);
}

/* levelLoadInstallRuntimePackage  593 instructions
 * contract : (copyHudPayloads,unused) -> false; optionally installs and relocates a runtime package, always ingests it, conditionally remaps regions, resets two runtime words, and enables render record flag 8
 * confidence: high -- source/header bases, all table indices and strides, four bank passes, hidden world-class id lane, optional-pointer handling, animation remaps, alignment, and unconditional tail are proven
 * matchable: NO -- all four resource-table address passes use MMI `plzcw`
 * risks    : every package count/offset and class mapping is trusted; short-relative animation tables can escape the package; repeated installation relocates several payloads in place again
 */
int levelLoadInstallRuntimePackage_Metropolis(int copyHudPayloads, int unused)
{
    unsigned char *header = (unsigned char *)g_levelMemoryLayout_Metropolis[3];
    unsigned char *runtimeBase = (unsigned char *)g_levelMemoryLayout_Metropolis[6];
    unsigned int *source = g_levelInstallSource_Metropolis;
    unsigned char *cursor = g_levelRuntimePayloadEnd_Metropolis;
    int decompressedBytes = 0;
    int i;

    if (copyHudPayloads != 0) {
        int *words;
        int *entry;
        short *animationHeader;
        int animationBytes;

        levelLoadCopyHudTexturePayloads_Metropolis(copyHudPayloads, unused);
        gfxResetTerrainPlayerTransforms_Metropolis();
        g_levelInstallRegionMask_Metropolis = 0;
        memCopyBlock16_Metropolis(header,
            (unsigned char *)source + source[2], source[3]);
        memCopy_Metropolis(g_levelHudGsStateCopy_Metropolis,
            g_gfxFrameConfigurationTable_Metropolis +
                g_gfxFrameConfiguration_Metropolis * 0x10, 0x10);
        words = (int *)header;
        levelLoadUploadTexturePages_Metropolis(
            (unsigned char *)source + source[4], words[0], words[33],
            header + words[1]);
        func_0x001264e0(0);
        decompressedBytes = assetDecompressWadPayload_Metropolis(
            (unsigned char *)source + source[18], runtimeBase);

        g_levelFrameTexGsState_Metropolis[0] =
            0x80000005C0000000ULL | 0x1DB08000ULL |
            (unsigned int)((g_renderScreenBaseX_Metropolis + words[36] * 4) >> 8) |
            ((unsigned long long)(unsigned int)
                ((g_renderScreenBaseY_Metropolis + words[37]) >> 8) << 37);
        g_levelFrameTexGsState_Metropolis[1] = 0x0000FFA0000000E0ULL;
        g_levelFrameTexGsState_Metropolis[2] = 0x0040000400004000ULL;
        g_levelFrameTexGsStateAlt_Metropolis[0] =
            0x8000000580000000ULL | 0x19B04000ULL |
            (unsigned int)((g_renderScreenBaseX_Metropolis + words[38] * 4) >> 8) |
            ((unsigned long long)(unsigned int)
                ((g_renderScreenBaseY_Metropolis + words[39]) >> 8) << 37);
        g_levelFrameTexGsStateAlt_Metropolis[1] = 0x0000FFA0000000E0ULL;
        g_levelFrameTexGsStateAlt_Metropolis[2] = 0x0040000400004000ULL;

        g_levelRuntimePackageBankBase_Metropolis = runtimeBase + words[24];
        levelInstallRelocateBankTable(header,
            g_levelRuntimePackageBankBase_Metropolis, 12, 13,
            &g_levelPackageTable0Count_Metropolis, g_levelPackageTable0_Metropolis);
        levelInstallRelocateBankTable(header,
            g_levelRuntimePackageBankBase_Metropolis, 14, 15,
            &g_levelResourceBankCount_Metropolis, g_levelResourceBankRuntimePtrs_Metropolis);
        levelInstallRelocateBankTable(header,
            g_levelRuntimePackageBankBase_Metropolis, 16, 17,
            &g_levelPackageTable2Count_Metropolis, g_levelPackageTable2_Metropolis);
        levelInstallRelocateBankTable(header,
            g_levelRuntimePackageBankBase_Metropolis, 18, 19,
            &g_levelPackageTable3Count_Metropolis, g_levelPackageTable3_Metropolis);

        g_levelTerrainPayload_Metropolis = runtimeBase + words[2];
        levelLoadRelocateTerrainPackets_Metropolis(
            g_levelTerrainPayload_Metropolis, header + words[13]);
        g_levelTerrainPayloadMirror_Metropolis = g_levelTerrainPayload_Metropolis;
        g_levelCollisionPayload_Metropolis =
            words[3] == 0 ? 0 : runtimeBase + words[3];
        g_collisionCellIndexBase_Metropolis = g_levelCollisionPayload_Metropolis;
        if (words[4] == 0) {
            g_levelViewGeometryState_Metropolis = 0;
            g_levelViewGeometry_Metropolis = 0;
        } else {
            g_levelViewGeometry_Metropolis = runtimeBase + words[4];
            levelLoadRelocateViewGeometry_Metropolis(g_levelViewGeometry_Metropolis);
        }
        g_levelRuntimeObjectPayload_Metropolis = runtimeBase + words[5];
        metropolisRecoveredDirectCall_00461540(g_levelRuntimeObjectPayload_Metropolis);
        g_levelRuntimeObjectPayloadMirror_Metropolis = g_levelRuntimeObjectPayload_Metropolis;

        entry = (int *)(header + words[7]);
        for (i = 0; i < words[6]; ++i, entry += 8) {
            void *record = entry[0] == 0 ? 0 : runtimeBase + entry[0];
            mobyRegisterClassRecord_Metropolis(record,
                header + words[15], entry + 4, entry[1]);
        }
        g_levelMobyClassTableMirror_Metropolis = g_mobyClassByMClass_Metropolis;
        levelLoadSortRuntimePackageRegionGapsNoop_Metropolis(
            header + words[7], words[6], header + words[9]);
        networkIntegrityInitChallengeTables_Metropolis();
        g_networkIntegrityChallengeState_Metropolis = 0;

        {
            short *oclass = (short *)(header + words[43]);
            while (*oclass >= 0) {
                unsigned int mclass = g_mobyMClassByOClass_Metropolis[*oclass];
                if (mclass != 0xFF)
                    g_mobyClassResourcePageByMClass_Metropolis[mclass] = 0xFFF00000;
                ++oclass;
            }
        }

        entry = (int *)(header + words[9]);
        for (i = 0; i < words[8]; ++i, entry += 8)
            metropolisRecoveredDirectCall_00460908(
                runtimeBase + entry[0], header + words[17], entry + 4, entry[1]);
        if (g_levelRegionRecords_Metropolis != 0)
            g_levelRegionRecordsMirror_Metropolis = g_levelRegionRecords_Metropolis;
        metropolisRecoveredDirectCall_00461778(header + words[9], words[8]);

        entry = (int *)(header + words[11]);
        for (i = 0; i < words[10]; ++i, entry += 12)
            levelLoadRegisterWorldClassRecord_Metropolis(
                runtimeBase + entry[0], header + words[19],
                (const unsigned char *)(entry + 4),
                (const short *)(entry + 8), entry[1]);
        if (g_levelWorldClassRecords_Metropolis[0] != 0)
            g_levelWorldClassRecordsMirror_Metropolis =
                g_levelWorldClassRecords_Metropolis[0];

        g_levelRuntimeResourceBase_Metropolis = runtimeBase + words[26];
        g_levelRuntimeResourceBaseMirror_Metropolis =
            g_levelRuntimeResourceBase_Metropolis;
        levelLoadBuildFrameTexTable_Metropolis(header + words[23], words[22]);
        if (words[41] == 0) {
            for (i = 0; i < 64; ++i)
                g_levelCachedHeaderVectors_Metropolis[i] = 0;
            g_levelCachedHeaderVectorTail_Metropolis = 0;
        } else {
            levelLoadCacheHeaderVectors_Metropolis(runtimeBase + words[41]);
        }
        g_levelRuntimeOptionalA_Metropolis =
            words[42] == 0 ? 0 : runtimeBase + words[42];
        g_levelRuntimeOptionalB_Metropolis =
            words[44] == 0 ? 0 : runtimeBase + words[44];
        g_levelRuntimeOptionalC_Metropolis =
            words[46] == 0 ? 0 : runtimeBase + words[46];

        if (words[45] == 0) {
            g_levelRuntimeRelocRecords_Metropolis = 0;
        } else {
            int *block = (int *)(runtimeBase + words[45]);
            int count = block[0];
            int relativeBase = block[1];
            int *record = block + 2;
            g_levelRuntimeRelocRecordCount_Metropolis = count;
            g_levelRuntimeRelocRecords_Metropolis = record;
            for (i = 0; i < count; ++i, record += 4)
                record[1] += (int)block + relativeBase;
        }

        g_levelTextureDictionaryPayload_Metropolis = runtimeBase + words[25];
        levelLoadRelocateTextureDictionary_Metropolis(
            header + words[27], g_levelTextureDictionaryPayload_Metropolis,
            header + words[21], words[20]);
        cursor = levelInstallAlign64(runtimeBase + decompressedBytes);
        if (g_levelResourceBankExpectedCount_Metropolis !=
                g_levelResourceBankCopyCount_Metropolis) {
            unsigned char *copyTail;
            g_levelResourceBankCopy_Metropolis = cursor;
            memCopyBlock16_Metropolis(cursor, header + words[13], words[12] * 0x10);
            copyTail = cursor + words[12] * 0x10;
            g_levelResourceBankCopyTail_Metropolis = copyTail;
            cursor = (unsigned char *)(((unsigned int)copyTail +
                g_levelResourceBankCopyCount_Metropolis * 2 + 0x7F) & 0xFFFFFFC0U);
        }

        animationHeader = (short *)(header + words[28]);
        g_levelAnimationRecordCount_Metropolis = animationHeader[1];
        animationBytes = g_levelAnimationRecordCount_Metropolis * 0x20;
        g_levelAnimationRecords_Metropolis = cursor;
        memCopy_Metropolis(cursor,
            (unsigned char *)animationHeader + animationHeader[0], animationBytes);
        for (i = 0; i < g_levelAnimationRecordCount_Metropolis; ++i) {
            unsigned char *record = cursor + i * 0x20;
            short sequence = *(short *)(record + 0x1A);
            if (sequence < animationHeader[3])
                *(unsigned short *)(record + 0x1A) = *(unsigned short *)(
                    (unsigned char *)animationHeader + animationHeader[2] + sequence * 4);
            else
                *(unsigned short *)(record + 0x1A) = 0xFFFF;
            *(int *)(record + 0x1C) = 0;
        }

        entry = (int *)(header + words[7]);
        for (i = 0; i < words[6]; ++i, entry += 8) {
            int oclass = entry[1];
            unsigned int mclass = g_mobyMClassByOClass_Metropolis[oclass];
            short classAnimationOffset = animationHeader[4 + i * 2];
            if (g_mobyLoadedOClassByMClass_Metropolis[mclass] == oclass) {
                int *sequence = (int *)((unsigned char *)animationHeader +
                    classAnimationOffset);
                int sequenceBase = *sequence++;
                unsigned char *classRecord =
                    (unsigned char *)g_mobyClassByMClass_Metropolis[mclass];
                int partCount = classRecord[0x0D];
                int part;
                for (part = 0; part < partCount; ++part) {
                    unsigned char *animationRecord =
                        *(unsigned char **)(classRecord + 0x28) + part * 0x20;
                    *(short *)(animationRecord + 0x1A) = (short)*sequence++;
                    *(int *)(animationRecord + 0x1C) = sequenceBase + 1;
                }
            }
        }
        g_levelRuntimePayloadEnd_Metropolis = levelInstallAlign64(cursor + animationBytes);
    }

    g_levelPostInstallValue_Metropolis =
        levelLoadIngestRuntimePackage_Metropolis(copyHudPayloads);
    if (g_levelPostInstallRegionState_Metropolis != 0) {
        if (copyHudPayloads != 0)
            levelTerrainApplyRegionRemap_Metropolis();
        levelRegionApplyVisibilityFilter_Metropolis(g_levelInstallRegionMask_Metropolis);
    }
    g_levelRuntimeWord2482a0_Metropolis = 0;
    g_levelRuntimeWord249160_Metropolis = 0;
    renderToggleRecordFlag8_Metropolis(1);
    return 0;
}
