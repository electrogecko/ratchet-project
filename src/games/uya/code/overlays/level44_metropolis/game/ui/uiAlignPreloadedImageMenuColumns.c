/* shelf-compile-profile: opt_stack */

typedef struct Moby
{
  float bSphere[4];
  float position[4];
  char state;
  unsigned char group;
  char mClass;
  unsigned char opacity;
  void *pClass;
  struct Moby *pChain;
  float scale;
  char updateDist;
  char drawn;
  short drawDist;
  unsigned short modeBits;
  unsigned short modeBits2;
  unsigned int lights;
  unsigned int primaryColor;
  char unk_40[0x24];
  void *pUpdate;
  void *pVar;
  char unk_6c[0x2];
  char shadow;
  char shadowIndex;
  float shadowPlane;
  float shadowRange;
  char unk_78[0x6];
  short color;
  float lSphere[4];
  void *guberMoby;
  char unk_94[0x14];
  char triggers;
  char standardDeathCalled;
  short oClass;
  char unk_ac[0xc];
  struct Moby *pParent;
  char unk_bc[0x4];
  float rMtx[12];
  float rotation[4];
} Moby;
typedef char uya_assert_Moby_is_0x100[((sizeof(Moby)) == 0x100) ? (1) : (-1)];
extern float g_uiTextWidthNormalization_Metropolis;
extern float vaGetTextWidthFunc_Metropolis(float, const void *, int);
extern float lerpFloat_Metropolis(float, float);
extern int uiPreloadedImageMenuTextWidgetId_Metropolis(void *, int, int);
extern int uiPreloadedImageMenuScrollTickWidgetId_Metropolis(void *, int);
extern void *uiGetPreloadedImageMenuCellString_Metropolis(void *, int, int);
extern int vaWidgetSetAlignmentFlags_Metropolis(int, int, int);
extern void vaWidgetSetScale_Metropolis(int, float, float);
extern void vaWidgetSetVisible_Metropolis(int, int);
extern void vaWidgetSetColor_Metropolis(int, unsigned int);
extern void uiBuildPreloadedImageMenuWidgets_Metropolis(void *);
extern void memFill32_Metropolis(void *, unsigned int, int);
extern void metropolisRecoveredDirectCall_004ac9f8(void *, unsigned int, unsigned int, unsigned int);
extern void uiPreloadedImageMenuNoop_Metropolis(void);
extern void uiAccumulatePreloadedImageMenuScrollDelta_Metropolis(void *);
extern void uiCommitPreloadedImageMenuScrollDelta_Metropolis(void *);
extern void uiPositionPreloadedImageMenuVisibleRows_Metropolis(void *);
extern void uiBindPreloadedImageMenuVisibleRows_Metropolis(void *);
extern void uiAdvancePausePulse_Metropolis(void);
extern void uiHandlePreloadedImageMenuNavigation_Metropolis(void *, int);
extern void vaWidgetSetPosition_Metropolis(int, float, float);
extern void vaWidgetSetText_Metropolis(int, void *);
extern void vaWidgetSetFrameContainerFlags_Metropolis(int, unsigned int, int);
extern void uiClampPreloadedImageMenuBaseRow_Metropolis(void *);
extern void uiColorPreloadedImageMenuCell_Metropolis(void *, int, int, int);
extern void soundPlayGlobalDefinition_Metropolis(int, int, void *);
extern void uiApplyPausePulseColor_Metropolis(int);
extern int uiDestroyPreloadedImageMenuWidgets_Metropolis(void *);
extern int uiPreloadedImageMenuRowContainerId_Metropolis(void *, int);
extern void vaCreateWidgetFrameContainer_Metropolis(int);
extern void vaFrameContainerSetPrimaryLocalFlag_Metropolis(int, int);
extern void vaAddFrameToContainer_Metropolis(int, int);
extern void vaCreateWidgetText_Metropolis(int, void *, unsigned int, float, float);
extern void vaWidgetSetLocalFlag40_Metropolis(int, int);
extern void vaCreateWidgetRectangle_Metropolis(int, unsigned int, int, float, float);
extern void vaSetLayerInActiveGroup_Metropolis(int, int);
void *uiInitPreloadedImageMenuSource_Metropolis(void *source);
void uiMeasurePreloadedImageMenuString_Metropolis(const void *text, float *outScale, float *outWidth);
void uiAlignPreloadedImageMenuColumns_Metropolis(void *source, int left, int right, int vertical)
{
  unsigned char *s = (unsigned char *) source;
  int i = 0;
  void *new_var;
  (void) left;
  (void) right;
  (void) vertical;
  while (i < ((*((int *) (s + 0x10))) + 2))
  {
    new_var = source;
    vaWidgetSetAlignmentFlags_Metropolis(uiPreloadedImageMenuTextWidgetId_Metropolis(new_var, 0, i), 1, 3);
    vaWidgetSetAlignmentFlags_Metropolis(uiPreloadedImageMenuTextWidgetId_Metropolis(new_var, 1, i), 2, 3);
    ++i;
  }

}

void uiUpdatePreloadedImageMenuScrollTicks_Metropolis(void *source);
void uiColorPreloadedImageMenuCell_Metropolis(void *source, int column, int visibleRow, int sourceRow);
int uiConfigurePreloadedImageMenuSource_Metropolis(void *source, const int *config);
void uiUpdatePreloadedImageMenu_Metropolis(void *source, int padBits);
void uiBindPreloadedImageMenuVisibleRows_Metropolis(void *source);
void uiHandlePreloadedImageMenuNavigation_Metropolis(void *source, int padBits);
void uiPositionPreloadedImageMenuVisibleRows_Metropolis(void *source);
void uiBuildPreloadedImageMenuWidgets_Metropolis(void *source);
