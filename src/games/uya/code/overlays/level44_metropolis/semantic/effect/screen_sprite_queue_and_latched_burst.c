/* Screen-space effect queue and the separate latched world-screen burst
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 { float x, y, z, w; } Vec4;

typedef struct EffectQueuedScreenSprite {
    Vec4 worldPosition;            /* +0x00, valid when usesWorldPosition == 1 */
    float scale;                   /* +0x10 */
    unsigned int color;            /* +0x14 */
    int textureId;                 /* +0x18 */
    float angle;                   /* +0x1c */
    unsigned int ownerWord;        /* +0x20, PS2 pointer */
    unsigned char usesWorldPosition; /* +0x24 */
    unsigned char cameraBucket;    /* +0x25 */
    short repeatCount;             /* +0x26 */
    float angleStep;               /* +0x28 */
    int drawMode;                  /* +0x2c */
    float normalizedScreenX;       /* +0x30 */
    float normalizedScreenY;       /* +0x34 */
    float extentX;                 /* +0x38 */
    float extentY;                 /* +0x3c */
} EffectQueuedScreenSprite;

typedef struct EffectLatchedScreenBurst {
    unsigned int ownerWord;        /* +0x00, PS2 pointer */
    int active;                    /* +0x04, exactly 1 means armed */
    float trigger;                 /* +0x08, cleared after one draw */
    unsigned int unused0c;         /* +0x0c */
    short alpha[16];               /* +0x10 */
    short textureId[16];           /* +0x30 */
    unsigned int rgb[16];          /* +0x50 */
    float displacementScale[16];   /* +0x90 */
    float sizeScale[16];           /* +0xd0 */
} EffectLatchedScreenBurst;

extern float vecDistance_Metropolis(const float *a, const float *b);       /* 0x452068 */
extern void vaWorldSpaceToScreenSpace_Metropolis(float *out, const float *world); /* 0x447ae8 */
extern void *vaGetEffectTex_Metropolis(int textureId);                    /* 0x44afb8 */
extern float vaFastSinf_Metropolis(float angle);                          /* 0x4524c0 */
extern float vaFastCosf_Metropolis(float angle);                          /* 0x4524a8 */
extern float angleAddWrapPi_Metropolis(float angle, float delta);         /* 0x452f08 */

/* Integer lanes `$4..$11`, then caller stack words at 0 and 8. */
extern void renderDrawEffectQuad_Metropolis(
    int x, int y, int width, int height, int u, int v, int uWidth, int vHeight,
    unsigned int color, void *texture);                                   /* 0x44cf30 */

/* Float lanes `$f12..$f18` and integer lanes `$4..$10` are independent. */
extern void vaDrawEffect_Metropolis(
    float x, float y, float width, float height, float angle, float pivotX, float pivotY,
    int uSize, int vSize, void *texture, unsigned int primitive,
    unsigned int color, int flipX, int flipY);                            /* 0x44d8e0 */

extern EffectQueuedScreenSprite g_effectQueuedScreenSprites[14];         /* 0x253ac0 */
extern int g_effectQueuedScreenSpriteCount;                               /* 0x253e40 */
extern int g_effectScreenQueueDisabledMode;                               /* 0x2412a8 */
extern int g_effectScreenQueueAlphaLimit;                                 /* 0x242598 */
extern int g_effectScreenQueuePersistentMode;                             /* 0x242a94 */
extern int g_effectScreenWidth;                                           /* 0x240480 */
extern int g_effectScreenHeight;                                          /* 0x240484 */
extern int g_effectBurstCenterX;                                          /* 0x240488 */
extern int g_effectBurstCenterY;                                          /* 0x24048c */
extern int g_effectProjectionCenterX;                                     /* 0x240490 */
extern int g_effectProjectionCenterY;                                     /* 0x240494 */
extern Vec4 g_vaGameCamera;                                                /* 0x24a040 */
extern EffectLatchedScreenBurst g_effectLatchedScreenBurst;               /* 0x24b1c0 */

#define MOBY_POSITION 0x0010
#define MOBY_STATE    0x0020

static float effectScreenClamp01(float value)
{
    if (1.0f < value) return 1.0f;
    if (value < 0.0f) return 0.0f;
    return value;
}

/* effectDrawLatchedWorldScreenBurst  888 bytes / 222 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: unknown
 * risks    : the meanings of the four parallel 16-entry tables are inferred from use
 *
 * ## AN ARMED BUT NONPOSITIVE TRIGGER STAYS ARMED
 *
 * `active != 1` or owner state bit `0x80` clears the active latch. Once those gates pass,
 * `trigger <= 0` merely returns; it does not clear either field. A positive trigger draws all
 * sixteen entries and is then reset to zero. The owner pointer is dereferenced without a null
 * check whenever active is one.
 *
 * ## THREE INDEPENDENT FADES MULTIPLY INTO THE ALPHA BYTE
 *
 * The first is `clamp(distance(camera,owner)-5,0,1)`. The other two are
 * `clamp(5.5-5*abs(displacement)/centreExtent,0,1)` for X and Y. Retail comparisons preserve a
 * NaN rather than forcing it to either endpoint, which `effectScreenClamp01` also does.
 *
 * ## THE FIRST QUAD HAS A 64-PIXEL BASE; THE OTHER FIFTEEN USE 32
 *
 * Each base is multiplied by its size table entry and truncated. Texture ids receive `+6`.
 * The render helper really consumes all eight integer registers plus color and texture in two
 * caller stack slots; Ghidra prints only its first four arguments.
 */
void effectDrawLatchedWorldScreenBurst_Metropolis(void)
{
    EffectLatchedScreenBurst *burst = &g_effectLatchedScreenBurst;
    unsigned char *owner;
    Vec4 projected;
    float centreX, centreY;
    float projectedX, projectedY;
    float directionX, directionY;
    float cameraDistance;
    int i;

    if (burst->active != 1) {
        burst->active = 0;
        return;
    }
    owner = (unsigned char *)(unsigned long)burst->ownerWord;
    if ((owner[MOBY_STATE] & 0x80) != 0) {
        burst->active = 0;
        return;
    }
    if (burst->trigger <= 0.0f) return;

    cameraDistance = vecDistance_Metropolis((const float *)&g_vaGameCamera,
                                             (const float *)(owner + MOBY_POSITION));
    centreX = (float)g_effectBurstCenterX;
    centreY = (float)g_effectBurstCenterY;
    vaWorldSpaceToScreenSpace_Metropolis((float *)&projected,
                                         (const float *)(owner + MOBY_POSITION));
    projectedX = (projected.x - (float)g_effectProjectionCenterX) * 0.0625f;
    projectedY = (projected.y - (float)g_effectProjectionCenterY) * 0.0625f;
    directionX = centreX - projectedX;
    directionY = centreY - projectedY;

    for (i = 0; i < 16; i++) {
        void *texture = vaGetEffectTex_Metropolis((int)burst->textureId[i] + 6);
        float displacementX = directionX * burst->displacementScale[i];
        float displacementY = directionY * burst->displacementScale[i];
        float screenX = centreX + displacementX;
        float screenY = centreY + displacementY;
        float fade = effectScreenClamp01(cameraDistance - 5.0f);
        float edgeX = effectScreenClamp01(5.5f - 5.0f *
            (__builtin_fabsf(displacementX) / centreX));
        float edgeY = effectScreenClamp01(5.5f - 5.0f *
            (__builtin_fabsf(displacementY) / centreY));
        int baseSize = i == 0 ? 64 : 32;
        int size = (int)((float)baseSize * burst->sizeScale[i]);
        unsigned int alpha = (unsigned int)(int)(fade * edgeX * edgeY *
                                                  (float)burst->alpha[i]);
        unsigned int color = (burst->rgb[i] & 0x00FFFFFFu) | (alpha << 24);
        int x = (int)(screenX - (float)(size >> 1));
        int y = (int)(screenY - (float)(size >> 1));
        renderDrawEffectQuad_Metropolis(x, y, size, size, 0, 0, size, size,
                                        color, texture);
    }
    burst->trigger = 0.0f;
}

/* effectDrawQueuedScreenSprite  796 bytes / 199 instructions
 * contract : (EffectQueuedScreenSprite *sprite, float screenX, float screenY) -> void
 * confidence: high
 * matchable: unknown
 * risks    : draw-mode names are not recoverable from the callee
 *
 * ## GHIDRA LOSES SCREEN Y AND SIX MORE FLOAT LANES ON EVERY DRAW
 *
 * Sprite state is `$4`; screen X/Y are `$f12/$f13`. The lower draw helper receives position,
 * extent, angle and two pivot fractions in `$f12..$f18`, while its texture/color/flip arguments
 * independently occupy `$4..$10`.
 *
 * Mode 0 repeats `repeatCount` times and advances a local angle by `angleStep` even after the
 * final draw. Mode 1 emits a rotated 2x2 tile using four calls and deliberately evaluates sine
 * twice and cosine twice. Mode 2 emits one tile with pivot `(0.5,0.5)`. Other modes do nothing.
 */
void effectDrawQueuedScreenSprite_Metropolis(
    EffectQueuedScreenSprite *sprite, float screenX, float screenY)
{
    void *texture;
    float angle;
    float width, height;
    int i;
    if (sprite == 0) return;

    texture = vaGetEffectTex_Metropolis(sprite->textureId);
    angle = sprite->angle;
    width = sprite->extentX * sprite->scale;
    height = sprite->extentY * sprite->scale;

    if (sprite->drawMode == 0) {
        for (i = 0; i < sprite->repeatCount; i++) {
            vaDrawEffect_Metropolis(screenX, screenY, width, height, angle, 0.0f, 0.0f,
                                    0x3F, 0x3F, texture, 0x00FFFFF3,
                                    sprite->color, 0, 0);
            angle = angleAddWrapPi_Metropolis(angle, sprite->angleStep);
        }
    } else if (sprite->drawMode == 1) {
        float yAxisX = sprite->extentY * vaFastSinf_Metropolis(angle) * sprite->scale;
        float yAxisY = sprite->extentY * vaFastCosf_Metropolis(angle) * sprite->scale;
        float xAxisX = sprite->extentX * vaFastCosf_Metropolis(angle) * sprite->scale;
        float xAxisY = -sprite->extentX * vaFastSinf_Metropolis(angle) * sprite->scale;
        vaDrawEffect_Metropolis(screenX, screenY, width, height, angle, 0.0f, 0.0f,
                                0x3F, 0x3F, texture, 0x00FFFFF3,
                                sprite->color, 0, 0);
        vaDrawEffect_Metropolis(screenX + xAxisX, screenY + xAxisY,
                                width, height, angle, 0.0f, 0.0f,
                                0x3F, 0x3F, texture, 0x00FFFFF3,
                                sprite->color, 1, 0);
        vaDrawEffect_Metropolis(screenX - yAxisX, screenY - yAxisY,
                                width, height, angle, 0.0f, 0.0f,
                                0x3F, 0x3F, texture, 0x00FFFFF3,
                                sprite->color, 0, 1);
        vaDrawEffect_Metropolis(screenX + xAxisX - yAxisX,
                                screenY + xAxisY - yAxisY,
                                width, height, angle, 0.0f, 0.0f,
                                0x3F, 0x3F, texture, 0x00FFFFF3,
                                sprite->color, 1, 1);
    } else if (sprite->drawMode == 2) {
        vaDrawEffect_Metropolis(screenX, screenY, width, height, angle, 0.5f, 0.5f,
                                0x3F, 0x3F, texture, 0x00FFFFF3,
                                sprite->color, 0, 0);
    }
}

/* effectQueueScreenSprite  616 bytes / 154 instructions
 * contract : (float scale, float angle, unsigned char cameraBucket, void *owner,
 *             unsigned int color, const Vec4 *worldPosition, int textureId, int drawMode,
 *             int ignoredRepeatCount, float angleStep, float normalizedX, float normalizedY,
 *             float extentX, float extentY) -> void
 * confidence: high
 * matchable: unknown
 * risks    : the semantic name of drawMode is unresolved
 *
 * ## FOURTEEN INPUTS, AND `$10` IS REALLY IGNORED
 *
 * Seven floats occupy `$f12..$f18`; seven integer-class arguments occupy `$4..$10`. Every
 * inspected caller writes `4` to `$10`, yet retail never reads it and writes literal `4` to the
 * record for non-default modes. The unused parameter stays in the contract because the callers
 * consistently pass it.
 *
 * ## DUPLICATES ARE OWNER-AND-POSITION EXACT
 *
 * Screen coordinates require exact float equality. World coordinates call `vecDistance` and
 * require an exact zero. The queue is disabled when global mode is two and caps at fourteen.
 * The color high byte is replaced when it exceeds the global alpha/priority limit.
 *
 * Draw mode `-1` is canonicalised to mode 2, angle step pi/2, and repeat count zero. Every other
 * mode stores its supplied angle step but hardcodes repeat count four.
 */
void effectQueueScreenSprite_Metropolis(
    float scale, float angle, unsigned char cameraBucket, void *owner,
    unsigned int color, const Vec4 *worldPosition, int textureId, int drawMode,
    int ignoredRepeatCount, float angleStep, float normalizedX, float normalizedY,
    float extentX, float extentY)
{
    unsigned int ownerWord = (unsigned int)(unsigned long)owner;
    int i;
    EffectQueuedScreenSprite *sprite;
    (void)ignoredRepeatCount;

    if (g_effectScreenQueueDisabledMode == 2) return;
    if (g_effectQueuedScreenSpriteCount >= 14) return;

    for (i = 0; i < g_effectQueuedScreenSpriteCount; i++) {
        EffectQueuedScreenSprite *existing = &g_effectQueuedScreenSprites[i];
        if (existing->ownerWord != ownerWord) continue;
        if (worldPosition == 0) {
            if (existing->usesWorldPosition == 0 &&
                existing->normalizedScreenX == normalizedX &&
                existing->normalizedScreenY == normalizedY)
                return;
        } else if (existing->usesWorldPosition == 1 &&
                   vecDistance_Metropolis((const float *)&existing->worldPosition,
                                          (const float *)worldPosition) == 0.0f) {
            return;
        }
    }

    sprite = &g_effectQueuedScreenSprites[g_effectQueuedScreenSpriteCount];
    sprite->ownerWord = ownerWord;
    sprite->scale = scale;
    sprite->textureId = textureId;
    sprite->angle = angle;
    sprite->extentX = extentX;
    sprite->extentY = extentY;
    sprite->color = color;
    sprite->cameraBucket = cameraBucket;
    if (g_effectScreenQueueAlphaLimit < (int)(color >> 24)) {
        sprite->color = (color & 0x00FFFFFFu) |
                        ((unsigned int)g_effectScreenQueueAlphaLimit << 24);
    }
    sprite->normalizedScreenX = normalizedX;
    sprite->normalizedScreenY = normalizedY;
    if (worldPosition == 0) {
        sprite->usesWorldPosition = 0;
    } else {
        sprite->usesWorldPosition = 1;
        sprite->worldPosition = *worldPosition;
    }
    if (drawMode == -1) {
        sprite->drawMode = 2;
        sprite->angleStep = 1.57079637f;
        sprite->repeatCount = 0;
    } else {
        sprite->drawMode = drawMode;
        sprite->repeatCount = 4;
        sprite->angleStep = angleStep;
    }
    g_effectQueuedScreenSpriteCount++;
}

/* effectDrawQueuedScreenSpritesForBucket  412 bytes / 103 instructions
 * contract : (unsigned char cameraBucket) -> void
 * confidence: high
 * matchable: unknown
 * risks    : persistent-mode lifetime is controlled outside this subsystem
 *
 * ## PERSISTENT MODE SHRINKS RECORDS IN PLACE
 *
 * With global `0x242a94 != 0`, every eligible draw multiplies the stored scale by 0.75 and the
 * queue survives. Repeated passes therefore shrink exponentially. With the global clear, scale
 * is untouched and the count is cleared after the pass; stale records remain in memory.
 *
 * World records project from GS sixteenth-pixel space back to pixels. Screen records multiply
 * normalized coordinates by integer display dimensions. Dead/null owners and owners in state
 * `0xfe` or `0xfd` are skipped but are not removed individually.
 */
void effectDrawQueuedScreenSpritesForBucket_Metropolis(unsigned char cameraBucket)
{
    int i;
    if (g_effectQueuedScreenSpriteCount == 0) return;

    for (i = 0; i < g_effectQueuedScreenSpriteCount; i++) {
        EffectQueuedScreenSprite *sprite = &g_effectQueuedScreenSprites[i];
        unsigned char *owner;
        float screenX, screenY;
        if (sprite->cameraBucket != cameraBucket || sprite->ownerWord == 0) continue;
        owner = (unsigned char *)(unsigned long)sprite->ownerWord;
        if (owner[MOBY_STATE] == 0xFE || owner[MOBY_STATE] == 0xFD) continue;

        if (sprite->usesWorldPosition == 0) {
            screenX = (float)g_effectScreenWidth * sprite->normalizedScreenX;
            screenY = (float)g_effectScreenHeight * sprite->normalizedScreenY;
        } else {
            Vec4 projected;
            vaWorldSpaceToScreenSpace_Metropolis((float *)&projected,
                                                 (const float *)&sprite->worldPosition);
            screenX = (projected.x - (float)g_effectProjectionCenterX) * 0.0625f;
            screenY = (projected.y - (float)g_effectProjectionCenterY) * 0.0625f;
        }
        if (g_effectScreenQueuePersistentMode != 0)
            sprite->scale *= 0.75f;
        effectDrawQueuedScreenSprite_Metropolis(sprite, screenX, screenY);
    }
    if (g_effectScreenQueuePersistentMode == 0)
        g_effectQueuedScreenSpriteCount = 0;
}
