// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D7F18 D_001D7F68

typedef struct { int value[3]; } Slots;

extern const Slots D_00243848, D_00243858, D_00243868;
extern unsigned char D_001D7F18[4];
extern float D_001D7F68;
extern int *D_002412A0;
extern int uiSelectActiveGroup_Metropolis(int group);
extern int vaWidgetSetFrameContainerFlags_Metropolis(int id, int mask, int enabled);
extern void *levelGetTextureProviderBase_Metropolis(void);
extern int vaWidgetSetFrameTexture_Metropolis(int id, void *source, int index);
extern int vaWidgetSetFrameTextureHandle_Metropolis(int id, float value);
extern int vaWidgetSetTexture_Metropolis(int id, int texture);
extern int vaWidgetSetColor_Metropolis(int id, int color);

/* The zero-texture path also clears a slot in the current group (group -1).
 * Only nonzero textures consult the per-group layout flag. */
void func_0049EF38(int texture, int alternate, int slot, int group)
{
    Slots ids = D_00243848;
    Slots normal = D_00243858;
    Slots other = D_00243868;

    if (group >= 0)
        uiSelectActiveGroup_Metropolis(group);
    if (texture < 0) {
        if (D_001D7F18[group])
            return;
        vaWidgetSetFrameContainerFlags_Metropolis(0x20014, 1, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(0x20015, 1, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(0x20016, 1, 1);
        if (*D_002412A0 == 1) {
            vaWidgetSetFrameTexture_Metropolis(0x20004, levelGetTextureProviderBase_Metropolis(), 98);
            vaWidgetSetFrameTexture_Metropolis(0x20003, levelGetTextureProviderBase_Metropolis(), 99);
            vaWidgetSetFrameTextureHandle_Metropolis(0x20003, 1.0f);
            vaWidgetSetFrameTextureHandle_Metropolis(0x20004, 1.0f);
        }
        vaWidgetSetFrameContainerFlags_Metropolis(0x20010, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x20011, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x20012, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x20007, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x20008, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x20009, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x2000A, 1, 0);
        D_001D7F18[group] = 1;
        return;
    }
    vaWidgetSetTexture_Metropolis(ids.value[slot], texture);
    if (alternate)
        vaWidgetSetColor_Metropolis(ids.value[slot], other.value[slot]);
    else
        vaWidgetSetColor_Metropolis(ids.value[slot], normal.value[slot]);
    if (!texture) {
        vaWidgetSetFrameContainerFlags_Metropolis(ids.value[slot], 1, 0);
        return;
    }
    if (D_001D7F18[group]) {
        vaWidgetSetFrameContainerFlags_Metropolis(0x20014, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x20015, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x20016, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x20017, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x20018, 1, 0);
        if (*D_002412A0 == 1) {
            vaWidgetSetFrameTexture_Metropolis(0x20004, levelGetTextureProviderBase_Metropolis(), 31);
            vaWidgetSetFrameTexture_Metropolis(0x20003, levelGetTextureProviderBase_Metropolis(), 32);
            vaWidgetSetFrameTextureHandle_Metropolis(0x20003, D_001D7F68);
            vaWidgetSetFrameTextureHandle_Metropolis(0x20004, D_001D7F68);
        }
        vaWidgetSetFrameContainerFlags_Metropolis(0x20010, 1, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(0x20011, 1, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(0x20012, 1, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(0x20007, 1, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(0x20008, 1, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(0x20009, 1, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(0x2000A, 1, 1);
        D_001D7F18[group] = 0;
    }
    vaWidgetSetFrameContainerFlags_Metropolis(ids.value[slot], 1, 1);
}
