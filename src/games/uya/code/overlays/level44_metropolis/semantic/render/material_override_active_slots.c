/* Material-override slot allocation, refresh, and bucket bookkeeping
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct MaterialOverrideVec4 {
    float x;
    float y;
    float z;
    float w;
} MaterialOverrideVec4;

typedef struct MaterialOverridePayload {
    float red;
    float green;
    float blue;
    float scalar;
    MaterialOverrideVec4 sphere;
} MaterialOverridePayload;

typedef struct MaterialOverrideMeta {
    short terrainInstanceStart;
    short terrainInstanceCount;
    short worldStart;
    short worldCount;
    short terrainStart;
    short terrainCount;
    short *bucketList;
    int state;
    unsigned char reserved[0x0c];
    MaterialOverrideVec4 appliedSphere;
} MaterialOverrideMeta;

typedef char material_override_payload_is_0x20[
    (sizeof(MaterialOverridePayload) == 0x20) ? 1 : -1];
typedef char material_override_meta_is_0x30[
    (sizeof(MaterialOverrideMeta) == 0x30) ? 1 : -1];

extern unsigned char D_262A80[];
extern unsigned char D_262B80[];
extern unsigned char D_262D00[];
extern int *D_2412A0;
extern MaterialOverrideVec4 D_242E50;
extern float D_249FD8;
extern MaterialOverrideVec4 D_2629C0;
extern MaterialOverrideVec4 D_2629D0;
extern int D_249064;
extern int D_2490B8[];

extern void memClearBlock16_Metropolis(void *memory, int size);
extern float angleAddWrapPi_Metropolis(float angle, float add);
extern float vaFastCosf_Metropolis(float angle);
extern float vaFastSinf_Metropolis(float angle);
extern float vecDistance_Metropolis(
    const MaterialOverrideVec4 *lhs,
    const MaterialOverrideVec4 *rhs);
extern void materialOverrideApplySlotBuckets_Metropolis(int slot);
extern void materialOverrideReapplySlotBuckets_Metropolis(int slot);

/* These three VU-assisted builders consume the sphere through $a3.  Ghidra
 * omitted that fourth argument because the routines load it with lqc2. */
extern short *metropolisRecoveredDirectCall_004bf670(
    short *cursor, short *end, int slot, const MaterialOverrideVec4 *sphere);
extern short *metropolisRecoveredDirectCall_004b4620(
    short *cursor, short *end, int slot, const MaterialOverrideVec4 *sphere);
extern short *metropolisRecoveredDirectCall_004ba300(
    short *cursor, short *end, int slot, const MaterialOverrideVec4 *sphere);
extern void gfxRemoveMaterialFromTerrainInstanceBuckets_Metropolis(
    short *begin, short *end, int slot);
extern void gfxRemoveMaterialFromWorldBuckets_Metropolis(
    short *begin, short *end, int slot);
extern void gfxRemoveMaterialFromTerrainBuckets_Metropolis(
    short *begin, short *end, int slot);

/* materialOverrideAllocPackedColorSlot_Metropolis  78 instructions
 * contract : reserve the first inactive single-player slot and decode packed
 *            RGB bytes into the engine's 1/128 color scale
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the high packed byte is intentionally ignored; 255 maps to
 *            1.9921875 rather than 1.0
 *
 * ## ALLOCATES ONE PACKED-COLOR MATERIAL OVERRIDE SLOT
 */
int materialOverrideAllocPackedColorSlot_Metropolis(
    float radius,
    float scalar,
    const MaterialOverrideVec4 *position,
    unsigned int packedColor)
{
    MaterialOverridePayload *payloads =
        (MaterialOverridePayload *)D_262A80;
    MaterialOverrideMeta *metadata = (MaterialOverrideMeta *)D_262B80;
    MaterialOverridePayload *payload;
    MaterialOverrideMeta *meta;
    int slot;

    if (*D_2412A0 >= 2)
        return -1;

    for (slot = 0; slot < 8 && metadata[slot].state != 0; ++slot) {
    }
    if (slot == 8)
        return -1;

    payload = &payloads[slot];
    payload->sphere = *position;
    payload->scalar = scalar;
    payload->sphere.w = radius;
    payload->red = (float)(packedColor & 0xff) * 0.0078125f;
    payload->green = (float)((packedColor >> 8) & 0xff) * 0.0078125f;
    payload->blue = (float)((packedColor >> 16) & 0xff) * 0.0078125f;

    meta = &metadata[slot];
    memClearBlock16_Metropolis(meta, 0x30);
    meta->state = 1;
    meta->bucketList = (short *)(D_262D00 + slot * 0x400);
    return slot;
}

/* materialOverrideAllocFloatColorSlot_Metropolis  59 instructions
 * contract : reserve the first inactive single-player slot and retain the
 *            three already-scaled float color lanes
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * ## ALLOCATES ONE FLOAT-COLOR MATERIAL OVERRIDE SLOT
 */
int materialOverrideAllocFloatColorSlot_Metropolis(
    float radius,
    float scalar,
    float red,
    float green,
    float blue,
    const MaterialOverrideVec4 *position)
{
    MaterialOverridePayload *payloads =
        (MaterialOverridePayload *)D_262A80;
    MaterialOverrideMeta *metadata = (MaterialOverrideMeta *)D_262B80;
    MaterialOverridePayload *payload;
    MaterialOverrideMeta *meta;
    int slot;

    if (*D_2412A0 >= 2)
        return -1;

    for (slot = 0; slot < 8 && metadata[slot].state != 0; ++slot) {
    }
    if (slot == 8)
        return -1;

    payload = &payloads[slot];
    payload->sphere = *position;
    payload->scalar = scalar;
    payload->sphere.w = radius;
    payload->red = red;
    payload->green = green;
    payload->blue = blue;

    meta = &metadata[slot];
    memClearBlock16_Metropolis(meta, 0x30);
    meta->state = 1;
    meta->bucketList = (short *)(D_262D00 + slot * 0x400);
    return slot;
}

/* materialOverrideUpdateActiveSlots_Metropolis  102 instructions
 * contract : refresh the global lighting vectors and rebuild active slots
 *            after their sphere moves by more than one unit in position or
 *            radius
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : vecDistance at 0x452068 tests xyz only; radius is the sphere's w
 *            lane and is checked separately
 *
 * ## UPDATES LIGHTING AND REBUILDS MOVED MATERIAL OVERRIDE SPHERES
 */
void materialOverrideUpdateActiveSlots_Metropolis(void)
{
    MaterialOverridePayload *payloads =
        (MaterialOverridePayload *)D_262A80;
    MaterialOverrideMeta *metadata = (MaterialOverrideMeta *)D_262B80;
    float angle;
    int slot;

    D_2629C0 = D_242E50;
    angle = angleAddWrapPi_Metropolis(D_249FD8, -0.8f);
    D_2629D0.x = vaFastCosf_Metropolis(angle) * 0.866f;
    D_2629D0.y = vaFastSinf_Metropolis(angle) * 0.866f;
    D_2629D0.z = -0.5f;
    D_2629D0.w = 0.0f;

    for (slot = 0; slot < 8; ++slot) {
        MaterialOverridePayload *payload = &payloads[slot];
        MaterialOverrideMeta *meta = &metadata[slot];
        float radiusDelta;

        if (meta->state == 0)
            continue;

        radiusDelta = payload->sphere.w - meta->appliedSphere.w;
        if (vecDistance_Metropolis(&payload->sphere, &meta->appliedSphere) <= 1.0f
            && (radiusDelta < 0.0f ? -radiusDelta : radiusDelta) <= 1.0f)
            continue;

        meta->appliedSphere = payload->sphere;
        if (meta->state == 1) {
            materialOverrideApplySlotBuckets_Metropolis(slot);
            meta->state = 2;
        } else if (meta->state == 2) {
            materialOverrideReapplySlotBuckets_Metropolis(slot);
        }
    }
}

/* materialOverrideApplySlotBuckets_Metropolis  116 instructions
 * contract : append the terrain-instance, world, and terrain bucket indices
 *            intersecting a slot sphere to its fixed 0x400-byte list and
 *            record each contiguous span
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : each later builder is skipped once a prior builder fills the
 *            list; existing later-span metadata is then left untouched
 *
 * ## APPLIES ONE SLOT TO THREE MATERIAL BUCKET DOMAINS
 */
void materialOverrideApplySlotBuckets_Metropolis(int slot)
{
    MaterialOverridePayload *payload =
        &((MaterialOverridePayload *)D_262A80)[slot];
    MaterialOverrideMeta *meta = &((MaterialOverrideMeta *)D_262B80)[slot];
    short *cursor = meta->bucketList;
    short *end = cursor + 0x200;
    int view;

    if (cursor >= end)
        return;

    meta->terrainInstanceStart = 0;
    cursor = metropolisRecoveredDirectCall_004bf670(
        cursor, end, slot, &payload->sphere);
    meta->terrainInstanceCount = (short)(cursor - meta->bucketList);

    for (view = 1; view < *D_2412A0; ++view) {
        short *bucket = meta->bucketList + meta->terrainInstanceStart;
        int item;

        for (item = 0; item < meta->terrainInstanceCount; ++item) {
            int bucketOffset = bucket[item] * 0x20;
            *(unsigned short *)(D_2490B8[view] + bucketOffset + 0x1a) =
                *(unsigned short *)(D_249064 + bucketOffset + 0x1a);
        }
    }

    if (cursor >= end)
        return;

    meta->worldStart = (short)(cursor - meta->bucketList);
    cursor = metropolisRecoveredDirectCall_004b4620(
        cursor, end, slot, &payload->sphere);
    meta->worldCount =
        (short)((cursor - meta->bucketList) - meta->worldStart);

    if (cursor >= end)
        return;

    meta->terrainStart = (short)(cursor - meta->bucketList);
    cursor = metropolisRecoveredDirectCall_004ba300(
        cursor, end, slot, &payload->sphere);
    meta->terrainCount =
        (short)((cursor - meta->bucketList) - meta->terrainStart);
}

/* materialOverrideFlushPendingBuckets_Metropolis  93 instructions
 * contract : remove a slot nibble from every recorded bucket, restore each
 *            split-screen terrain-instance mask from view zero, and clear all
 *            six list-span fields
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : a non-NULL list triggers all three removal calls even when their
 *            recorded span count is zero
 *
 * ## REMOVES ONE SLOT FROM ALL RECORDED MATERIAL BUCKETS
 */
void materialOverrideFlushPendingBuckets_Metropolis(int slot)
{
    MaterialOverrideMeta *meta = &((MaterialOverrideMeta *)D_262B80)[slot];
    short *begin;
    short *end;
    int view;

    if (meta->bucketList == 0)
        return;

    begin = meta->bucketList + meta->terrainInstanceStart;
    end = begin + meta->terrainInstanceCount;
    gfxRemoveMaterialFromTerrainInstanceBuckets_Metropolis(begin, end, slot);

    for (view = 1; view < *D_2412A0; ++view) {
        short *bucket = meta->bucketList + meta->terrainInstanceStart;
        int item;

        for (item = 0; item < meta->terrainInstanceCount; ++item) {
            int bucketOffset = bucket[item] * 0x20;
            *(unsigned short *)(D_2490B8[view] + bucketOffset + 0x1a) =
                *(unsigned short *)(D_249064 + bucketOffset + 0x1a);
        }
    }

    begin = meta->bucketList + meta->worldStart;
    end = begin + meta->worldCount;
    meta->terrainInstanceStart = 0;
    meta->terrainInstanceCount = 0;
    gfxRemoveMaterialFromWorldBuckets_Metropolis(begin, end, slot);

    begin = meta->bucketList + meta->terrainStart;
    end = begin + meta->terrainCount;
    meta->worldStart = 0;
    meta->worldCount = 0;
    gfxRemoveMaterialFromTerrainBuckets_Metropolis(begin, end, slot);
    meta->terrainCount = 0;
    meta->terrainStart = 0;
}
