/* Point-light allocation, refresh, and geometry membership bookkeeping
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct PointLightVec4 {
    float x;
    float y;
    float z;
    float w;
} PointLightVec4;

typedef struct PointLightPayload {
    float red;
    float green;
    float blue;
    float scalar; /* opaque fourth payload lane; not radius */
    PointLightVec4 sphere;
} PointLightPayload;

typedef struct PointLightMeta {
    short tieStart;
    short tieCount;
    short shrubStart;
    short shrubCount;
    short tfragStart;
    short tfragCount;
    short *objectIndexList;
    int state;
    unsigned char reserved[0x0c];
    PointLightVec4 appliedSphere;
} PointLightMeta;

typedef char point_light_payload_is_0x20[
    (sizeof(PointLightPayload) == 0x20) ? 1 : -1];
typedef char point_light_meta_is_0x30[
    (sizeof(PointLightMeta) == 0x30) ? 1 : -1];

extern unsigned char D_262A80[];
extern unsigned char D_262B80[];
extern unsigned char D_262D00[];
extern int *D_2412A0;
extern PointLightVec4 D_242E50;
extern float D_249FD8;
extern PointLightVec4 D_2629C0;
extern PointLightVec4 D_2629D0;
extern int D_249064;
extern int D_2490B8[];

extern void memClearBlock16_Metropolis(void *memory, int size);
extern float angleAddWrapPi_Metropolis(float angle, float add);
extern float vaFastCosf_Metropolis(float angle);
extern float vaFastSinf_Metropolis(float angle);
extern float vecDistance_Metropolis(
    const PointLightVec4 *lhs,
    const PointLightVec4 *rhs);
extern void AttachPointLight_Metropolis(int slot);
extern void ReattachPointLight_Metropolis(int slot);

/* These three VU-assisted builders consume the sphere through $a3.  Ghidra
 * omitted that fourth argument because the routines load it with lqc2. */
extern short *TieAttachPointLight_Metropolis(
    short *cursor, short *end, int slot, const PointLightVec4 *sphere);
extern short *ShrubAttachPointLight_Metropolis(
    short *cursor, short *end, int slot, const PointLightVec4 *sphere);
extern short *TfragAttachPointLight_Metropolis(
    short *cursor, short *end, int slot, const PointLightVec4 *sphere);
extern void TieDetachPointLight_Metropolis(
    short *begin, short *end, int slot);
extern void ShrubDetachPointLight_Metropolis(
    short *begin, short *end, int slot);
extern void TfragDetachPointLight_Metropolis(
    short *begin, short *end, int slot);

/* CreatePointLightPacked_Metropolis  78 instructions
 * contract : reserve the first inactive single-player slot and decode packed
 *            RGB bytes into the engine's 1/128 color scale
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the high packed byte is intentionally ignored; 255 maps to
 *            1.9921875 rather than 1.0
 *
 * ## ALLOCATES ONE POINT LIGHT FROM LOW-BYTE-RED PACKED COLOR
 */
int CreatePointLightPacked_Metropolis(
    float radius,
    float scalar,
    const PointLightVec4 *position,
    unsigned int packedColor)
{
    PointLightPayload *payloads =
        (PointLightPayload *)D_262A80;
    PointLightMeta *metadata = (PointLightMeta *)D_262B80;
    PointLightPayload *payload;
    PointLightMeta *meta;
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
    meta->objectIndexList = (short *)(D_262D00 + slot * 0x400);
    return slot;
}

/* CreatePointLightFloat_Metropolis  59 instructions
 * contract : reserve the first inactive single-player slot and retain the
 *            three already-scaled float color lanes
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * ## ALLOCATES ONE POINT LIGHT FROM FLOAT COLOR LANES
 */
int CreatePointLightFloat_Metropolis(
    float radius,
    float scalar,
    float red,
    float green,
    float blue,
    const PointLightVec4 *position)
{
    PointLightPayload *payloads =
        (PointLightPayload *)D_262A80;
    PointLightMeta *metadata = (PointLightMeta *)D_262B80;
    PointLightPayload *payload;
    PointLightMeta *meta;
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
    meta->objectIndexList = (short *)(D_262D00 + slot * 0x400);
    return slot;
}

/* UpdatePointLights_Metropolis  102 instructions
 * contract : refresh the global lighting vectors and rebuild active slots
 *            after their sphere moves by more than one unit in position or
 *            radius
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : vecDistance at 0x452068 tests xyz only; radius is the sphere's w
 *            lane and is checked separately
 *
 * ## UPDATES LIGHTING AND REBUILDS CHANGED POINT-LIGHT MEMBERSHIP
 */
void UpdatePointLights_Metropolis(void)
{
    PointLightPayload *payloads =
        (PointLightPayload *)D_262A80;
    PointLightMeta *metadata = (PointLightMeta *)D_262B80;
    float angle;
    int slot;

    D_2629C0 = D_242E50;
    angle = angleAddWrapPi_Metropolis(D_249FD8, -0.8f);
    D_2629D0.x = vaFastCosf_Metropolis(angle) * 0.866f;
    D_2629D0.y = vaFastSinf_Metropolis(angle) * 0.866f;
    D_2629D0.z = -0.5f;
    D_2629D0.w = 0.0f;

    for (slot = 0; slot < 8; ++slot) {
        PointLightPayload *payload = &payloads[slot];
        PointLightMeta *meta = &metadata[slot];
        float radiusDelta;

        if (meta->state == 0)
            continue;

        radiusDelta = payload->sphere.w - meta->appliedSphere.w;
        if (vecDistance_Metropolis(&payload->sphere, &meta->appliedSphere) <= 1.0f
            && (radiusDelta < 0.0f ? -radiusDelta : radiusDelta) <= 1.0f)
            continue;

        meta->appliedSphere = payload->sphere;
        if (meta->state == 1) {
            AttachPointLight_Metropolis(slot);
            meta->state = 2;
        } else if (meta->state == 2) {
            ReattachPointLight_Metropolis(slot);
        }
    }
}

/* AttachPointLight_Metropolis  116 instructions
 * contract : append the TIE, shrub, and tfrag object indices
 *            intersecting a slot sphere to its fixed 0x400-byte list and
 *            record each contiguous span
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : each later builder is skipped once a prior builder fills the
 *            list; existing later-span metadata is then left untouched
 *
 * ## ATTACHES ONE POINT LIGHT TO THREE GEOMETRY FAMILIES
 */
void AttachPointLight_Metropolis(int slot)
{
    PointLightPayload *payload =
        &((PointLightPayload *)D_262A80)[slot];
    PointLightMeta *meta = &((PointLightMeta *)D_262B80)[slot];
    short *cursor = meta->objectIndexList;
    short *end = cursor + 0x200;
    int view;

    if (cursor >= end)
        return;

    meta->tieStart = 0;
    cursor = TieAttachPointLight_Metropolis(
        cursor, end, slot, &payload->sphere);
    meta->tieCount = (short)(cursor - meta->objectIndexList);

    for (view = 1; view < *D_2412A0; ++view) {
        short *bucket = meta->objectIndexList + meta->tieStart;
        int item;

        for (item = 0; item < meta->tieCount; ++item) {
            int bucketOffset = bucket[item] * 0x20;
            *(unsigned short *)(D_2490B8[view] + bucketOffset + 0x1a) =
                *(unsigned short *)(D_249064 + bucketOffset + 0x1a);
        }
    }

    if (cursor >= end)
        return;

    meta->shrubStart = (short)(cursor - meta->objectIndexList);
    cursor = ShrubAttachPointLight_Metropolis(
        cursor, end, slot, &payload->sphere);
    meta->shrubCount =
        (short)((cursor - meta->objectIndexList) - meta->shrubStart);

    if (cursor >= end)
        return;

    meta->tfragStart = (short)(cursor - meta->objectIndexList);
    cursor = TfragAttachPointLight_Metropolis(
        cursor, end, slot, &payload->sphere);
    meta->tfragCount =
        (short)((cursor - meta->objectIndexList) - meta->tfragStart);
}

/* DetachPointLight_Metropolis  93 instructions
 * contract : remove a light-slot nibble from each recorded object, copy each
 *            split-screen TIE mask from view zero, and clear all
 *            six list-span fields
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : a non-NULL list triggers all three removal calls even when their
 *            recorded span count is zero
 *
 * ## DETACHES ONE POINT LIGHT FROM ALL RECORDED GEOMETRY
 */
void DetachPointLight_Metropolis(int slot)
{
    PointLightMeta *meta = &((PointLightMeta *)D_262B80)[slot];
    short *begin;
    short *end;
    int view;

    if (meta->objectIndexList == 0)
        return;

    begin = meta->objectIndexList + meta->tieStart;
    end = begin + meta->tieCount;
    TieDetachPointLight_Metropolis(begin, end, slot);

    for (view = 1; view < *D_2412A0; ++view) {
        short *bucket = meta->objectIndexList + meta->tieStart;
        int item;

        for (item = 0; item < meta->tieCount; ++item) {
            int bucketOffset = bucket[item] * 0x20;
            *(unsigned short *)(D_2490B8[view] + bucketOffset + 0x1a) =
                *(unsigned short *)(D_249064 + bucketOffset + 0x1a);
        }
    }

    begin = meta->objectIndexList + meta->shrubStart;
    end = begin + meta->shrubCount;
    meta->tieStart = 0;
    meta->tieCount = 0;
    ShrubDetachPointLight_Metropolis(begin, end, slot);

    begin = meta->objectIndexList + meta->tfragStart;
    end = begin + meta->tfragCount;
    meta->shrubStart = 0;
    meta->shrubCount = 0;
    TfragDetachPointLight_Metropolis(begin, end, slot);
    meta->tfragCount = 0;
    meta->tfragStart = 0;
}
