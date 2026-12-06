/* The particle update dispatch table (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

/* 129 slots at 0x292d80, indexed directly by the particle's type byte -- see
 * `vaUpdateParts` in `dispatch_and_input.c`, which calls
 * `(*(code *)(&DAT_00292d80)[part[0]])(part)`. */
extern void *g_partUpdate[129];   /* 0x292d80 */

/* All of these are declared elsewhere; listed here only as the table's contents. */
#define DECLARE_PART_UPDATE(name) extern void name(void *part)
DECLARE_PART_UPDATE(LAB_489038);
DECLARE_PART_UPDATE(LAB_489130);
DECLARE_PART_UPDATE(LAB_48a508);
DECLARE_PART_UPDATE(LAB_48a790);
DECLARE_PART_UPDATE(LAB_48aa18);
DECLARE_PART_UPDATE(LAB_48ac20);
DECLARE_PART_UPDATE(LAB_48acc8);
DECLARE_PART_UPDATE(LAB_48b5b0);
DECLARE_PART_UPDATE(LAB_48b6f8);
DECLARE_PART_UPDATE(LAB_48c070);
DECLARE_PART_UPDATE(LAB_48c560);
DECLARE_PART_UPDATE(LAB_48ce88);
DECLARE_PART_UPDATE(LAB_48dce0);
DECLARE_PART_UPDATE(LAB_48e360);
DECLARE_PART_UPDATE(LAB_48e9c8);
DECLARE_PART_UPDATE(LAB_48eeb8);
DECLARE_PART_UPDATE(LAB_48f030);
DECLARE_PART_UPDATE(LAB_48fab0);
DECLARE_PART_UPDATE(LAB_48fbc0);
DECLARE_PART_UPDATE(LAB_48fcd8);
DECLARE_PART_UPDATE(LAB_490fb8);
DECLARE_PART_UPDATE(LAB_4919f0);
DECLARE_PART_UPDATE(LAB_491a90);
DECLARE_PART_UPDATE(LAB_491c50);
DECLARE_PART_UPDATE(LAB_492228);
DECLARE_PART_UPDATE(LAB_492380);
DECLARE_PART_UPDATE(LAB_4924b8);
DECLARE_PART_UPDATE(LAB_492ae0);
DECLARE_PART_UPDATE(LAB_492f70);
DECLARE_PART_UPDATE(LAB_493b70);
DECLARE_PART_UPDATE(LAB_493ca0);
DECLARE_PART_UPDATE(LAB_493f70);
DECLARE_PART_UPDATE(LAB_494360);
DECLARE_PART_UPDATE(LAB_4944b0);
DECLARE_PART_UPDATE(LAB_4955c8);
DECLARE_PART_UPDATE(LAB_4959a0);
DECLARE_PART_UPDATE(LAB_495b20);
DECLARE_PART_UPDATE(LAB_496bc8);
DECLARE_PART_UPDATE(LAB_497138);
DECLARE_PART_UPDATE(LAB_497a18);
DECLARE_PART_UPDATE(LAB_497bf8);
DECLARE_PART_UPDATE(LAB_497ce0);
DECLARE_PART_UPDATE(LAB_498118);
DECLARE_PART_UPDATE(LAB_498780);
DECLARE_PART_UPDATE(LAB_4988f0);
DECLARE_PART_UPDATE(LAB_498a60);
DECLARE_PART_UPDATE(LAB_498a70);
DECLARE_PART_UPDATE(LAB_498d28);
DECLARE_PART_UPDATE(LAB_498f48);
DECLARE_PART_UPDATE(LAB_499420);
DECLARE_PART_UPDATE(LAB_499d30);
DECLARE_PART_UPDATE(LAB_49a180);
DECLARE_PART_UPDATE(vaPartType01UpdateFadeTextureFrame);
DECLARE_PART_UPDATE(vaPartType04UpdateScaleAndDampVelocity);
DECLARE_PART_UPDATE(vaPartType07UpdateLifetimeAlphaRise);
DECLARE_PART_UPDATE(vaPartType08UpdateMoveColorLerpFrame);
DECLARE_PART_UPDATE(vaPartType0bUpdateDampedVelocityDrift);
DECLARE_PART_UPDATE(vaPartType0dUpdateTwoPhaseAlphaScale);
DECLARE_PART_UPDATE(vaPartType0fUpdateColorLerpMoveSpin);
DECLARE_PART_UPDATE(vaPartType10UpdateDistanceFadeMove);
DECLARE_PART_UPDATE(vaPartType12UpdatePulsingAlphaScroll);
DECLARE_PART_UPDATE(vaPartType13UpdateRotatingAlphaDecay);
DECLARE_PART_UPDATE(vaPartType14UpdatePulsingAlphaFall);
DECLARE_PART_UPDATE(vaPartType15UpdateColorLerpMoveShrink);
DECLARE_PART_UPDATE(vaPartType17UpdateStagedAlphaVelocity);
DECLARE_PART_UPDATE(vaPartType19UpdateCollisionColorFade);
DECLARE_PART_UPDATE(vaPartType1bUpdateMoveAlphaLifetime);
DECLARE_PART_UPDATE(vaPartType1cUpdatePulsingAlphaMove);
DECLARE_PART_UPDATE(vaPartType1dUpdateFollowedAlphaSpiral);
DECLARE_PART_UPDATE(vaPartType21UpdateLifetime);
DECLARE_PART_UPDATE(vaPartType22UpdateDampedBounceGlyph);
DECLARE_PART_UPDATE(vaPartType23UpdateGroundProbeFade);
DECLARE_PART_UPDATE(vaPartType24UpdateDistanceToGlobalPoint);
DECLARE_PART_UPDATE(vaPartType28UpdateTextureFrameDamped);
DECLARE_PART_UPDATE(vaPartType29UpdateOptionalLifetime);
DECLARE_PART_UPDATE(vaPartType2aUpdateTextureFrameDamped);
DECLARE_PART_UPDATE(vaPartType2cUpdateFadeScaleLifetime);
DECLARE_PART_UPDATE(vaPartType2dUpdateMoveFadeAlpha);
DECLARE_PART_UPDATE(vaPartType2eUpdateRiseDampedFade);
DECLARE_PART_UPDATE(vaPartType2fDampVelocity);
DECLARE_PART_UPDATE(vaPartType32UpdateMoveFrameCull);
DECLARE_PART_UPDATE(vaPartType34UpdateColorScaleLifetime);
DECLARE_PART_UPDATE(vaPartType35UpdateTwoPhaseScaleFade);
DECLARE_PART_UPDATE(vaPartType39UpdateRiseAlphaLifetime);
DECLARE_PART_UPDATE(vaPartType3bUpdateFollowedLifetime);
DECLARE_PART_UPDATE(vaPartType3cUpdateCollisionColorFade);
DECLARE_PART_UPDATE(vaPartType3eUpdateFollowOffsetFade);
DECLARE_PART_UPDATE(vaPartType40UpdateMoveFrameCull);
DECLARE_PART_UPDATE(vaPartType41UpdateCollisionColorFade);
DECLARE_PART_UPDATE(vaPartType42UpdateMoveFadeAlpha);
DECLARE_PART_UPDATE(vaPartType43UpdateColorStepChild);
DECLARE_PART_UPDATE(vaPartType46UpdateFadeAlpha);
DECLARE_PART_UPDATE(vaPartType49UpdateMoveAccelerateThreshold);
DECLARE_PART_UPDATE(vaPartType4aUpdateScaleFromSource);
DECLARE_PART_UPDATE(vaPartType4cUpdateColorLifetime);
DECLARE_PART_UPDATE(vaPartType4eUpdateTwoPhaseSourceFade);
DECLARE_PART_UPDATE(vaPartType4fUpdateMoveFollowColorLerp);
DECLARE_PART_UPDATE(vaPartType50UpdateBoundsDampedColor);
DECLARE_PART_UPDATE(vaPartType52UpdateTextureFrameDamped);
DECLARE_PART_UPDATE(vaPartType53UpdateRiseFrameCull);
DECLARE_PART_UPDATE(vaPartType58UpdateAlphaScaleFall);
DECLARE_PART_UPDATE(vaPartType59UpdateOptionalLifetimeVu);
DECLARE_PART_UPDATE(vaPartType5aUpdateRandomTickLifetime);
DECLARE_PART_UPDATE(vaPartType5bUpdateColorMoveFall);
DECLARE_PART_UPDATE(vaPartType5cUpdateTwoPhaseScaleFade);
DECLARE_PART_UPDATE(vaPartType5fUpdateTimedVectorStep);
DECLARE_PART_UPDATE(vaPartType60DampVelocity);
DECLARE_PART_UPDATE(vaPartType61UpdateAlphaMoveWorldOffset);
DECLARE_PART_UPDATE(vaPartType63UpdateDampedVelocity);
DECLARE_PART_UPDATE(vaPartType64UpdateFollowUntilHeight);
DECLARE_PART_UPDATE(vaPartType65UpdateOrbitSource);
DECLARE_PART_UPDATE(vaPartType66UpdateDampedVelocity);
DECLARE_PART_UPDATE(vaPartType68UpdateGroundRelativeFade);
DECLARE_PART_UPDATE(vaPartType6bUpdateTwoPhaseColorScale);
DECLARE_PART_UPDATE(vaPartType6dUpdateDampedDrift);
DECLARE_PART_UPDATE(vaPartType6eUpdateColorJitter);
DECLARE_PART_UPDATE(vaPartType74UpdateVectorOffsetScale);
DECLARE_PART_UPDATE(vaPartType76UpdateVectorOffsetFade);
DECLARE_PART_UPDATE(vaPartType78UpdateCallback);
DECLARE_PART_UPDATE(vaPartType79UpdateDampedVelocity);
DECLARE_PART_UPDATE(vaPartType7bUpdateMultiStageSourceColor);
DECLARE_PART_UPDATE(vaPartType7cUpdateCollisionSphereFade);
DECLARE_PART_UPDATE(vaPartType7dUpdateColorScaleFloorCull);
DECLARE_PART_UPDATE(vaPartType7fUpdateColorMoveFall);
#undef DECLARE_PART_UPDATE

/* vaInitPartDispatchTable  414 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## 125 ENTRIES OVER A 129-SLOT RANGE, WITH FOUR GAPS
 *
 * Indices 0x00..0x80 are written except **0x3A, 0x47, 0x51 and 0x72**, which are left at
 * whatever the BSS holds. `vaUpdateParts` indexes this table with no bound check and no null
 * check, so a particle allocated with one of those four types calls through uninitialised
 * memory.
 *
 * Nothing in the reconstructed spawners allocates those types, so the gaps are unreachable in
 * practice -- but they are gaps, not padding, and the table is not self-describing.
 *
 * ## THE STORES ARE NOT IN INDEX ORDER
 *
 * The emitted sequence begins 0, 4, 7, 8, 14, 15, 16, ... 23, then doubles back to 1, 2, 3,
 * 5, 6, 9, ... The compiler scheduled 128 independent stores to minimise `lui` reloads: each
 * run shares a high half-word of the destination address. Reordering them into index order
 * changes the emitted code.
 *
 * That is why this function is reconstructed in **store order** rather than sorted -- the
 * order is the artefact.
 *
 * ## 53 OF THE 125 TARGETS HAVE NO SYMBOL
 *
 * They are emitted as raw addresses (`LAB_...`) because the function table is the only thing
 * that references them -- there is no call site for the symbol recovery to work from. Those
 * particle types have update functions that this project has not named, and their spawners
 * (where they exist) are the only other evidence of what they do.
 *
 * The 72 named ones line up with the spawners reconstructed in batches 86-94, which is the
 * cross-check that the type byte really is this table's index.
 */
void vaInitPartDispatchTable_Metropolis(void)
{
    g_partUpdate[0x00] = LAB_48a508;
    g_partUpdate[0x04] = vaPartType04UpdateScaleAndDampVelocity;
    g_partUpdate[0x07] = vaPartType07UpdateLifetimeAlphaRise;
    g_partUpdate[0x08] = vaPartType08UpdateMoveColorLerpFrame;
    g_partUpdate[0x0E] = LAB_48c560;
    g_partUpdate[0x0F] = vaPartType0fUpdateColorLerpMoveSpin;
    g_partUpdate[0x10] = vaPartType10UpdateDistanceFadeMove;
    g_partUpdate[0x11] = LAB_48ce88;
    g_partUpdate[0x12] = vaPartType12UpdatePulsingAlphaScroll;
    g_partUpdate[0x13] = vaPartType13UpdateRotatingAlphaDecay;
    g_partUpdate[0x14] = vaPartType14UpdatePulsingAlphaFall;
    g_partUpdate[0x15] = vaPartType15UpdateColorLerpMoveShrink;
    g_partUpdate[0x16] = LAB_489038;
    g_partUpdate[0x17] = vaPartType17UpdateStagedAlphaVelocity;
    g_partUpdate[0x01] = vaPartType01UpdateFadeTextureFrame;
    g_partUpdate[0x02] = LAB_48a790;
    g_partUpdate[0x03] = LAB_48aa18;
    g_partUpdate[0x05] = LAB_48ac20;
    g_partUpdate[0x06] = LAB_48acc8;
    g_partUpdate[0x09] = LAB_48b5b0;
    g_partUpdate[0x0A] = LAB_48b6f8;
    g_partUpdate[0x0B] = vaPartType0bUpdateDampedVelocityDrift;
    g_partUpdate[0x0C] = LAB_48c070;
    g_partUpdate[0x0D] = vaPartType0dUpdateTwoPhaseAlphaScale;
    g_partUpdate[0x18] = LAB_48dce0;
    g_partUpdate[0x19] = vaPartType19UpdateCollisionColorFade;
    g_partUpdate[0x1A] = LAB_48e360;
    g_partUpdate[0x1B] = vaPartType1bUpdateMoveAlphaLifetime;
    g_partUpdate[0x1C] = vaPartType1cUpdatePulsingAlphaMove;
    g_partUpdate[0x1D] = vaPartType1dUpdateFollowedAlphaSpiral;
    g_partUpdate[0x1E] = LAB_48e9c8;
    g_partUpdate[0x1F] = LAB_48eeb8;
    g_partUpdate[0x20] = LAB_48f030;
    g_partUpdate[0x21] = vaPartType21UpdateLifetime;
    g_partUpdate[0x26] = LAB_48fbc0;
    g_partUpdate[0x2D] = vaPartType2dUpdateMoveFadeAlpha;
    g_partUpdate[0x24] = vaPartType24UpdateDistanceToGlobalPoint;
    g_partUpdate[0x25] = LAB_48fab0;
    g_partUpdate[0x2E] = vaPartType2eUpdateRiseDampedFade;
    g_partUpdate[0x33] = LAB_491c50;
    g_partUpdate[0x22] = vaPartType22UpdateDampedBounceGlyph;
    g_partUpdate[0x23] = vaPartType23UpdateGroundProbeFade;
    g_partUpdate[0x2B] = LAB_490fb8;
    g_partUpdate[0x2C] = vaPartType2cUpdateFadeScaleLifetime;
    g_partUpdate[0x34] = vaPartType34UpdateColorScaleLifetime;
    g_partUpdate[0x37] = LAB_492380;
    g_partUpdate[0x27] = LAB_48fcd8;
    g_partUpdate[0x28] = vaPartType28UpdateTextureFrameDamped;
    g_partUpdate[0x31] = LAB_491a90;
    g_partUpdate[0x32] = vaPartType32UpdateMoveFrameCull;
    g_partUpdate[0x38] = LAB_4924b8;
    g_partUpdate[0x39] = vaPartType39UpdateRiseAlphaLifetime;
    g_partUpdate[0x29] = vaPartType29UpdateOptionalLifetime;
    g_partUpdate[0x2A] = vaPartType2aUpdateTextureFrameDamped;
    g_partUpdate[0x2F] = vaPartType2fDampVelocity;
    g_partUpdate[0x30] = LAB_4919f0;
    g_partUpdate[0x35] = vaPartType35UpdateTwoPhaseScaleFade;
    g_partUpdate[0x36] = LAB_492228;
    g_partUpdate[0x3B] = vaPartType3bUpdateFollowedLifetime;
    g_partUpdate[0x3C] = vaPartType3cUpdateCollisionColorFade;
    g_partUpdate[0x3D] = LAB_492ae0;
    g_partUpdate[0x3E] = vaPartType3eUpdateFollowOffsetFade;
    g_partUpdate[0x3F] = LAB_492f70;
    g_partUpdate[0x40] = vaPartType40UpdateMoveFrameCull;
    g_partUpdate[0x41] = vaPartType41UpdateCollisionColorFade;
    g_partUpdate[0x42] = vaPartType42UpdateMoveFadeAlpha;
    g_partUpdate[0x43] = vaPartType43UpdateColorStepChild;
    g_partUpdate[0x44] = LAB_493b70;
    g_partUpdate[0x45] = LAB_493ca0;
    g_partUpdate[0x4F] = vaPartType4fUpdateMoveFollowColorLerp;
    g_partUpdate[0x4A] = vaPartType4aUpdateScaleFromSource;
    g_partUpdate[0x50] = vaPartType50UpdateBoundsDampedColor;
    g_partUpdate[0x56] = LAB_4959a0;
    g_partUpdate[0x53] = vaPartType53UpdateRiseFrameCull;
    g_partUpdate[0x49] = vaPartType49UpdateMoveAccelerateThreshold;
    g_partUpdate[0x54] = LAB_4955c8;
    g_partUpdate[0x57] = LAB_495b20;
    g_partUpdate[0x58] = vaPartType58UpdateAlphaScaleFall;
    g_partUpdate[0x5A] = vaPartType5aUpdateRandomTickLifetime;
    g_partUpdate[0x5D] = LAB_489130;
    g_partUpdate[0x46] = vaPartType46UpdateFadeAlpha;
    g_partUpdate[0x48] = LAB_493f70;
    g_partUpdate[0x4B] = LAB_494360;
    g_partUpdate[0x4C] = vaPartType4cUpdateColorLifetime;
    g_partUpdate[0x4D] = LAB_4944b0;
    g_partUpdate[0x4E] = vaPartType4eUpdateTwoPhaseSourceFade;
    g_partUpdate[0x52] = vaPartType52UpdateTextureFrameDamped;
    g_partUpdate[0x59] = vaPartType59UpdateOptionalLifetimeVu;
    g_partUpdate[0x5B] = vaPartType5bUpdateColorMoveFall;
    g_partUpdate[0x5C] = vaPartType5cUpdateTwoPhaseScaleFade;
    g_partUpdate[0x5E] = LAB_496bc8;
    g_partUpdate[0x5F] = vaPartType5fUpdateTimedVectorStep;
    g_partUpdate[0x60] = vaPartType60DampVelocity;
    g_partUpdate[0x61] = vaPartType61UpdateAlphaMoveWorldOffset;
    g_partUpdate[0x62] = LAB_497138;
    g_partUpdate[0x63] = vaPartType63UpdateDampedVelocity;
    g_partUpdate[0x64] = vaPartType64UpdateFollowUntilHeight;
    g_partUpdate[0x65] = vaPartType65UpdateOrbitSource;
    g_partUpdate[0x66] = vaPartType66UpdateDampedVelocity;
    g_partUpdate[0x67] = LAB_497a18;
    g_partUpdate[0x55] = LAB_489130;
    g_partUpdate[0x68] = vaPartType68UpdateGroundRelativeFade;
    g_partUpdate[0x80] = LAB_49a180;
    g_partUpdate[0x6B] = vaPartType6bUpdateTwoPhaseColorScale;
    g_partUpdate[0x6A] = LAB_497ce0;
    g_partUpdate[0x6C] = LAB_498118;
    g_partUpdate[0x6E] = vaPartType6eUpdateColorJitter;
    g_partUpdate[0x6D] = vaPartType6dUpdateDampedDrift;
    g_partUpdate[0x6F] = LAB_498780;
    g_partUpdate[0x70] = LAB_4988f0;
    g_partUpdate[0x71] = LAB_498a60;
    g_partUpdate[0x69] = LAB_497bf8;
    g_partUpdate[0x73] = LAB_498a70;
    g_partUpdate[0x74] = vaPartType74UpdateVectorOffsetScale;
    g_partUpdate[0x75] = LAB_498d28;
    g_partUpdate[0x76] = vaPartType76UpdateVectorOffsetFade;
    g_partUpdate[0x77] = LAB_498f48;
    g_partUpdate[0x78] = vaPartType78UpdateCallback;
    g_partUpdate[0x79] = vaPartType79UpdateDampedVelocity;
    g_partUpdate[0x7A] = LAB_499420;
    g_partUpdate[0x7B] = vaPartType7bUpdateMultiStageSourceColor;
    g_partUpdate[0x7C] = vaPartType7cUpdateCollisionSphereFade;
    g_partUpdate[0x7D] = vaPartType7dUpdateColorScaleFloorCull;
    g_partUpdate[0x7E] = LAB_499d30;
    g_partUpdate[0x7F] = vaPartType7fUpdateColorMoveFall;
}
