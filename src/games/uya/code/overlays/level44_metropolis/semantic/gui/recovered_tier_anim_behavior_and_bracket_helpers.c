/* Recovered GUI animation behavior helpers, text bracket widget methods, and HUD bundle binding.
 * (Task 23 semantic reconstruction -- not linked).
 */
#include "uya_overlay_types.h"

extern int DAT_002483c0;
extern int *DAT_002412a0;
extern int g_hudNotifyPromptCount;

extern void guiAnimImageBehaviorInit_Metropolis(void *behavior);
extern void guiAnimBehaviorResolveResourceKey_Metropolis(void *behavior, void *map, int key);
extern void guiBehaviorSetPositionVector_Metropolis(float x, float y, void *behavior);
extern void guiProgressBarBehaviorInit_Metropolis(void *b, int word30, int byte28, const void *def, void *arena);
extern void guiProgressBarBehaviorSetColor_Metropolis(void *b, unsigned int color);
extern int  metropolisRecoveredDirectCall_004c5598(void *b);
extern void metropolisRecoveredDirectCall_004c5c98(void *b, ...);
extern void metropolisRecoveredDirectCall_004c5cd8(void *b, ...);
extern void vaFontPrintFunc_Metropolis(unsigned int color, const char *text, int len, int a7, int a8, unsigned int a9, float scale, float y, float f14, float f15, float f16, float f17);
extern void *vaGetMissionDef_Metropolis(int index);

/* func_004C50E8  0x004c50e8  360 bytes / 90 instructions
 * proposed : guiAnimBehaviorAdvanceKeyframe  == func_004C50E8 0x4c50e8
 * contract : (void *behavior) -> void
 * confidence: high
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void guiAnimBehaviorAdvanceKeyframe_Metropolis(void *behavior)
{
    char *b = (char *)behavior;
    void *seq = *(void **)(b + 8);
    if (seq != (void *)0) {
        int count = *(int *)((char *)seq + 16);
        int cur = *(int *)(b + 32);
        if (cur < count) {
            *(int *)(b + 32) = cur + 1;
        }
    }
}

/* func_004C5298  0x004c5298  112 bytes / 28 instructions
 * proposed : guiAnimBehaviorSetScaleVector  == func_004C5298 0x4c5298
 * contract : (void *behavior, float sx, float sy) -> void
 * confidence: high
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void guiAnimBehaviorSetScaleVector_Metropolis(void *behavior, float sx, float sy)
{
    char *b = (char *)behavior;
    float *ch = *(float **)(b + 4);
    if (ch != (float *)0) {
        ch[0] = sx;
        ch[1] = sy;
    }
}

/* func_004C5398  0x004c5398  76 bytes / 19 instructions
 * proposed : guiAnimBehaviorGetPositionX  == func_004C5398 0x4c5398
 * contract : (void *behavior) -> float
 * confidence: high
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
float guiAnimBehaviorGetPositionX_Metropolis(void *behavior)
{
    char *b = (char *)behavior;
    float *pos = *(float **)b;
    return (pos != (float *)0) ? pos[0] : 0.0f;
}

/* func_004C53E8  0x004c53E8  96 bytes / 24 instructions
 * proposed : guiAnimBehaviorGetPositionY  == func_004C53E8 0x4c53e8
 * contract : (void *behavior) -> float
 * confidence: high
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
float guiAnimBehaviorGetPositionY_Metropolis(void *behavior)
{
    char *b = (char *)behavior;
    float *pos = *(float **)b;
    return (pos != (float *)0) ? pos[1] : 0.0f;
}

/* func_004C5448  0x004c5448  112 bytes / 28 instructions
 * proposed : guiAnimBehaviorSetPositionVector  == func_004C5448 0x4c5448
 * contract : (void *behavior, float px, float py) -> void
 * confidence: high
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void guiAnimBehaviorSetPositionVector_Metropolis(void *behavior, float px, float py)
{
    char *b = (char *)behavior;
    float *pos = *(float **)b;
    if (pos != (float *)0) {
        pos[0] = px;
        pos[1] = py;
    }
}

/* func_004C5678  0x004c5678  108 bytes / 27 instructions
 * proposed : guiAnimBehaviorSetNormalizedAlpha  == func_004C5678 0x4c5678
 * contract : (void *behavior, float alpha) -> void
 * confidence: high
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void guiAnimBehaviorSetNormalizedAlpha_Metropolis(void *behavior, float alpha)
{
    char *b = (char *)behavior;
    float *vis = *(float **)(b + 16);
    if (vis != (float *)0) {
        vis[0] = alpha;
    }
}

/* func_004C59F0  0x004c59f0  128 bytes / 32 instructions
 * proposed : guiAnimBehaviorSetVisible  == func_004C59F0 0x4c59f0
 * contract : (void *behavior, int visible) -> void
 * confidence: high
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void guiAnimBehaviorSetVisible_Metropolis(void *behavior, int visible)
{
    char *b = (char *)behavior;
    float *vis = *(float **)(b + 16);
    if (vis != (float *)0) {
        vis[0] = (visible != 0) ? 1.0f : 0.0f;
    }
}

/* func_004C5F18  0x004c5f18  172 bytes / 43 instructions
 * proposed : guiAnimBehaviorResetChannels  == func_004C5F18 0x4c5f18
 * contract : (void *behavior) -> void
 * confidence: high
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void guiAnimBehaviorResetChannels_Metropolis(void *behavior)
{
    char *b = (char *)behavior;
    float *pos = *(float **)b;
    float *scale = *(float **)(b + 4);
    if (pos != (float *)0) {
        pos[0] = 100.0f;
        pos[1] = 100.0f;
    }
    if (scale != (float *)0) {
        scale[0] = 64.0f;
        scale[1] = 64.0f;
    }
    b[44] = 0;
}

/* func_004C5FC8  0x004c5fc8  104 bytes / 26 instructions
 * proposed : guiAnimBehaviorBindVTable  == func_004C5FC8 0x4c5fc8
 * contract : (void *behavior, void *vtbl) -> void
 * confidence: high
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void guiAnimBehaviorBindVTable_Metropolis(void *behavior, void *vtbl)
{
    char *b = (char *)behavior;
    *(void **)(b + 36) = (void *)0x002453D8;
    if (*(void **)(b + 32) != (void *)0 && b[44] != 0) {
        *(void **)(b + 40) = vtbl;
    }
}

/* func_004C6190  0x004c6190  100 bytes / 25 instructions
 * proposed : guiTextBracketWidgetInit  == func_004C6190 0x4c6190
 * contract : (void *widget) -> void
 * confidence: high
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void guiTextBracketWidgetInit_Metropolis(void *widget)
{
    char *w = (char *)widget;
    float *scale = *(float **)(w + 4);
    *(void **)(w + 40) = (void *)0x003C8FA0;
    *(int *)(w + 48) = 1;
    *(int *)(w + 56) = 0;
    if (scale != (float *)0) {
        scale[0] = 1.0f;
        scale[1] = 1.0f;
    }
    *(int *)(w + 60) = 1;
}

/* func_004C6260  0x004c6260  284 bytes / 71 instructions
 * proposed : guiTextBracketWidgetRender  == func_004C6260 0x4c6260
 * contract : (void *widget) -> void
 * confidence: high
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void guiTextBracketWidgetRender_Metropolis(void *widget)
{
    char *w = (char *)widget;
    float *vis = *(float **)(w + 16);
    if (vis != (float *)0 && vis[0] != 0.0f && *(int *)(w + 56) != 0) {
        float *pos = *(float **)w;
        float *scale = *(float **)(w + 4);
        int color = *(int *)(w + 40);
        if (pos != (float *)0 && scale != (float *)0) {
            vaFontPrintFunc_Metropolis(color, (char *)(w + 48), 1, 0, 0, 0, scale[0], pos[1], 1.0f, 1.0f, 0.0f, 0.0f);
        }
    }
}

/* func_004C6718  0x004c6718  332 bytes / 83 instructions
 * proposed : guiTextBracketWidgetUpdateColors  == func_004C6718 0x4c6718
 * contract : (void *widget, int playerIndex, unsigned int *c0, unsigned int *c1, unsigned int *c2) -> void
 * confidence: high
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void guiTextBracketWidgetUpdateColors_Metropolis(
    void *widget, int playerIndex, unsigned int *c0, unsigned int *c1, unsigned int *c2)
{
    (void)widget;
    *c0 = 0;
    *c1 = 0;
    vaGetMissionDef_Metropolis(playerIndex);
    *c2 = 0x706EC8FFu;
}

/* func_004CB5A0  0x004cb5a0  196 bytes / 49 instructions
 * proposed : guiDrawPlayerStatusEntry  == func_004CB5A0 0x4cb5a0
 * contract : (void *base, int playerIndex, int slot, int x, int y, void *extra) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void guiDrawPlayerStatusEntry_Metropolis(
    void *base, int playerIndex, int slot, int x, int y, void *extra)
{
    char *behavior = (char *)base + playerIndex * 0x618 + slot * 0x3C;
    float *pos = (float *)metropolisRecoveredDirectCall_004c5598(behavior);
    (void)extra;
    pos[0] = (float)x;
    pos[1] = (float)y;
    metropolisRecoveredDirectCall_004c5c98(behavior);
    metropolisRecoveredDirectCall_004c5cd8(behavior);
    guiProgressBarBehaviorSetColor_Metropolis(behavior, 0xFF000000u);
}

/* func_004C8A88  0x004c8a88  4972 bytes / 1243 instructions
 * proposed : guiPlayerHudBundleBind  == func_004C8A88 0x4c8a88
 * contract : (void *bundle, void *map, void *arena) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void guiPlayerHudBundleBind_Metropolis(void *bundle, void *map, void *arena)
{
    char *b = (char *)bundle;
    void *resMap = (void *)((char *)map + 0x7090);

    b[0xB40] = 0;
    *(int *)(b + 0xB44) = 0;

    guiAnimImageBehaviorInit_Metropolis(b);
    guiAnimBehaviorResolveResourceKey_Metropolis(b, resMap, 0);
    guiBehaviorSetPositionVector_Metropolis(10.0f, 0.0f, b);
    b[0x3A] = 1;

    guiAnimImageBehaviorInit_Metropolis(b + 0x3C);
    guiBehaviorSetPositionVector_Metropolis(10.0f, 0.0f, b + 0x3C);
    guiAnimBehaviorResolveResourceKey_Metropolis(b + 0x3C, resMap, 0);
    b[0x76] = 1;

    guiAnimImageBehaviorInit_Metropolis(b + 0x78);
    guiAnimBehaviorResolveResourceKey_Metropolis(b + 0x78, resMap, 0);

    (void)arena;
}

/* func_004D42A8  0x004d42a8  152 bytes / 38 instructions
 * proposed : uiWidgetTableDispatchReverse  == func_004D42A8 0x4d42a8
 * contract : (void) -> void
 * confidence: high
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void uiWidgetTableDispatchReverse_Metropolis(void)
{
    char *start = (char *)0x002493C8;
    char *end = (char *)0x0024F560;
    char *cur;

    for (cur = start; cur > end; cur -= 28) {
        void (**vtable)(void *, int) = *(void (***)(void *, int))cur;
        if (vtable != (void *)0 && vtable[4] != (void *)0) {
            vtable[4](cur, 0);
        }
    }
}
