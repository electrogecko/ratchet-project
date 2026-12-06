/* OClass 18df billboard drawing and its 18e1 animation child
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern float angleAddWrapPi_Metropolis(float angle, float delta);                 /* 0x452f08 */
extern float vaFastCosf_Metropolis(float angle);                                  /* 0x4524a8 */
extern unsigned int vaColorLerpFunc_Metropolis(unsigned int a, unsigned int b,
                                                float t);                           /* 0x453028 */
extern float randomFloatRange_Metropolis(float lo, float hi);                     /* 0x474788 */
extern void vaDrawBillboardQuad_Metropolis(const float *position, int texture,
                                            unsigned int color, int flags,
                                            float scale, float rotation, float z); /* 0x4506e8 */
extern void effectOClass18dfUpdateVisualRecordSegments_Metropolis(
    void *moby, void *record);                                                     /* 0x3cc1a8 */
extern void *vaMobyCreateFunc_Metropolis(int oClass, int pvarBytes);              /* 0x46a400 */
extern void mobySetColorRgb_Metropolis(void *moby, int r, int g, int b);          /* 0x46c8c0 */
extern void mobyGetJointWorldPosition_Metropolis(void *moby, int joint,
                                                  float *out);                     /* 0x46bb60 */
extern void mobyAnimBlendToSequence_Metropolis(void *moby, int sequence,
                                                int a, int b);                     /* 0x474e40 */
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(void *moby);             /* 0x46d628 */
extern void mobyRefreshTransformBoundsOnly_Metropolis(void *moby);                /* 0x46d7c8 */
extern void vaMobyDeleteFunc_Metropolis(void *moby);                              /* 0x46a7b0 */

extern float g_effect18dfDrawPhase;              /* 0x246aec */
extern float g_effect18dfBillboardPosition[4];   /* 0x249770 */
extern unsigned char g_effect18dfVisualRecords[]; /* 0x386640, 3 * 0xa0 */

typedef struct Vec4 { float x, y, z, w; } Vec4;

#define MOBY_POSITION     0x0010
#define MOBY_STATE        0x0020
#define MOBY_SCALE        0x002C
#define MOBY_UPDATE_DIST  0x0030
#define MOBY_DRAWN        0x0031
#define MOBY_DRAW_DIST    0x0032
#define MOBY_MODE_BITS    0x0034
#define MOBY_ANIM_SEQ     0x0043
#define MOBY_ANIM_SPEED   0x0048
#define MOBY_ANIM_FLAGS   0x0060
#define MOBY_PVAR         0x0068
#define MOBY_ROT_MATRIX   0x00C0
#define MOBY_OCLASS       0x00AA

void effectOClass18dfDrawLinkedVisualRecords_Metropolis(void *moby);

/* effectOClass18dfDrawCallback  436 bytes / 109 instructions
 * contract : (void *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE PHASE STEP AND BILLBOARD ROTATIONS ARE HIDDEN FLOAT ARGUMENTS
 *
 * Phase advances by exactly 0.125 through `$f13`. Ghidra loses that lane and also loses the
 * rotation/depth floats from all three billboard calls. The cosine is remapped to `0..1`; it
 * drives three sizes and two alpha lerps. Linked records draw first, then the three global quads.
 */
void effectOClass18dfDrawCallback_Metropolis(void *moby)
{
    float pulse;
    unsigned int colorA, colorB, colorC;

    g_effect18dfDrawPhase = angleAddWrapPi_Metropolis(g_effect18dfDrawPhase, 0.125f);
    pulse = (vaFastCosf_Metropolis(g_effect18dfDrawPhase) + 1.0f) * 0.5f;
    colorA = vaColorLerpFunc_Metropolis(0x2F007F00, 0x3F007F00, pulse);
    colorB = vaColorLerpFunc_Metropolis(0x2F7F7F7F, 0x5F7F7F7F, pulse);
    colorC = vaColorLerpFunc_Metropolis(0x10208040, 0x10208040, pulse);

    effectOClass18dfDrawLinkedVisualRecords_Metropolis(moby);
    vaDrawBillboardQuad_Metropolis(g_effect18dfBillboardPosition, 0x31, colorA, 1,
                                    pulse * 0.125f + 0.125f, 0.125f, 0.0f);
    vaDrawBillboardQuad_Metropolis(g_effect18dfBillboardPosition, 0x31, colorB, 1,
                                    pulse * 0.0625f + 0.0625f, 0.124f, 0.0f);
    vaDrawBillboardQuad_Metropolis(g_effect18dfBillboardPosition, 0x0B, colorC, 1,
                                    pulse * 0.19999999f + 0.15f, 0.123f, 0.0f);
}

/* effectOClass18dfDrawLinkedVisualRecords  368 bytes / 92 instructions
 * contract : (void *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : record field meanings beyond owner/disabled are owned by VU decline callees
 *
 * Exactly three 0xa0-byte records are visited. A matching owner always runs the VU segment
 * updater; drawing follows only when record `+0x94` is zero. Each of three sizes is independently
 * randomized and multiplied by five. Hidden upper bounds are 0.25, 0.125, and 0.35.
 */
void effectOClass18dfDrawLinkedVisualRecords_Metropolis(void *moby)
{
    int i;
    for (i = 0; i < 3; i++) {
        unsigned char *record = g_effect18dfVisualRecords + i * 0xA0;
        if (*(void **)(record + 0x8C) == moby) {
            effectOClass18dfUpdateVisualRecordSegments_Metropolis(moby, record);
            if (*(int *)(record + 0x94) == 0) {
                vaDrawBillboardQuad_Metropolis((float *)(record + 0x30), 0x31,
                    0x3F007F00, 1, randomFloatRange_Metropolis(0.125f, 0.25f) * 5.0f,
                    1.25f, 0.0f);
                vaDrawBillboardQuad_Metropolis((float *)(record + 0x30), 0x31,
                    0x5F7F7F7F, 1, randomFloatRange_Metropolis(0.0625f, 0.125f) * 5.0f,
                    1.24f, 0.0f);
                vaDrawBillboardQuad_Metropolis((float *)(record + 0x30), 0x0B,
                    0x10003F00, 1, randomFloatRange_Metropolis(0.15f, 0.35f) * 5.0f,
                    1.23f, 0.0f);
            }
        }
    }
}

/* effectOClass18dfCreate18e1Child  224 bytes / 56 instructions
 * contract : (void *parent, float childScale) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : source-level argument order is ABI-ambiguous; roles are register-proven
 *
 * The creator stores parent/scale in pvar `+0/+4`, obtains joint-zero position, copies all three
 * parent rotation-matrix rows, and only blends to sequence zero when allocator animSeq is nonzero.
 */
void *effectOClass18dfCreate18e1Child_Metropolis(void *parent, float childScale)
{
    unsigned char *moby = (unsigned char *)vaMobyCreateFunc_Metropolis(0x18E1, 0x80);
    unsigned char *pvars;
    if (moby == 0) return 0;
    pvars = *(unsigned char **)(moby + MOBY_PVAR);
    *(void **)(pvars + 0x00) = parent;
    *(float *)(pvars + 0x04) = childScale;
    *(unsigned short *)(moby + MOBY_DRAW_DIST) = 0x00FF;
    moby[MOBY_UPDATE_DIST] = 0xFF;
    moby[MOBY_DRAWN] = 1;
    mobySetColorRgb_Metropolis(moby, 0x80, 0x80, 0x80);
    mobyGetJointWorldPosition_Metropolis(parent, 0, (float *)(moby + MOBY_POSITION));
    *(Vec4 *)(moby + MOBY_ROT_MATRIX + 0x00) = *(const Vec4 *)((unsigned char *)parent + MOBY_ROT_MATRIX + 0x00);
    *(Vec4 *)(moby + MOBY_ROT_MATRIX + 0x10) = *(const Vec4 *)((unsigned char *)parent + MOBY_ROT_MATRIX + 0x10);
    *(Vec4 *)(moby + MOBY_ROT_MATRIX + 0x20) = *(const Vec4 *)((unsigned char *)parent + MOBY_ROT_MATRIX + 0x20);
    if (moby[MOBY_ANIM_SEQ] != 0) mobyAnimBlendToSequence_Metropolis(moby, 0, 0, 10);
    mobyRefreshTransformBoundsAndGrid_Metropolis(moby);
    moby[MOBY_STATE] = 0;
    *(unsigned short *)(moby + MOBY_MODE_BITS) |= 5;
    return moby;
}

/* effectOClass18e1ChildUpdate  540 bytes / 135 instructions
 * contract : (void *moby) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Parent validity is strict: oClass 18df, live state, and parent pvar `+0x14` must point back to
 * this child. Parent pvar `+0x24 == 0` freezes the child before its state machine. Animation flag
 * bit 1 means completion and drives states 0,2,3,5,7 in different directions.
 */
void effectOClass18e1ChildUpdate_Metropolis(void *mobyPtr)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *pvars;
    unsigned char *parent;
    unsigned char *parentPvars;
    int next = -1;

    if (moby == 0 || (pvars = *(unsigned char **)(moby + MOBY_PVAR)) == 0) return;
    parent = *(unsigned char **)(pvars + 0x00);
    if (parent == 0 || *(short *)(parent + MOBY_OCLASS) != 0x18DF
        || parent[MOBY_STATE] == 0xFE || parent[MOBY_STATE] == 0xFD) {
        vaMobyDeleteFunc_Metropolis(moby); return;
    }
    parentPvars = *(unsigned char **)(parent + MOBY_PVAR);
    if (*(void **)(parentPvars + 0x14) != moby) { vaMobyDeleteFunc_Metropolis(moby); return; }
    if (*(int *)(parentPvars + 0x24) == 0) return;

    switch (moby[MOBY_STATE]) {
    case 0:
        if ((moby[MOBY_ANIM_FLAGS] & 2) != 0) { next = 1; *(float *)(moby + MOBY_ANIM_SPEED) = 1.0f; }
        break;
    case 1:
        if (parent[MOBY_STATE] == 2) next = 3;
        else if (parent[MOBY_STATE] == 8) next = 2;
        if (next >= 0) *(float *)(moby + MOBY_ANIM_SPEED) = 1.0f;
        break;
    case 2:
        if ((moby[MOBY_ANIM_FLAGS] & 2) != 0) { vaMobyDeleteFunc_Metropolis(moby); return; }
        break;
    case 3:
        if ((moby[MOBY_ANIM_FLAGS] & 2) != 0) next = 4;
        break;
    case 4:
        if ((unsigned int)(parent[MOBY_STATE] - 3u) < 3u) next = 5;
        break;
    case 5:
        if ((moby[MOBY_ANIM_FLAGS] & 2) != 0) *(float *)(moby + MOBY_ANIM_SPEED) = 0.0f;
        if ((unsigned int)(parent[MOBY_STATE] - 6u) < 2u) {
            *(float *)(moby + MOBY_ANIM_SPEED) = 1.0f; next = 7;
        }
        break;
    case 6: break;
    case 7:
        if ((moby[MOBY_ANIM_FLAGS] & 2) != 0) next = 1;
        break;
    default: next = 1; break;
    }

    if (next >= 0) {
        if (moby[MOBY_ANIM_SEQ] != (unsigned char)next)
            mobyAnimBlendToSequence_Metropolis(moby, next, 0, 10);
        moby[MOBY_STATE] = (unsigned char)next;
    }
    mobyRefreshTransformBoundsOnly_Metropolis(moby);
}
