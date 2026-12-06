/* shelf-compile-profile: g8_opt_stack_fast */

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
extern unsigned char g_pauseVisualSecondaryEnabled_Metropolis;
extern unsigned int g_pauseVisualWidescreen_Metropolis;
extern int g_pauseVisualLeftSlider_Metropolis;
extern int g_pauseVisualRightSlider_Metropolis;
extern int g_renderWideMode_Metropolis;
extern float g_pausePulsePosition_Metropolis;
extern float g_pausePulseDirection_Metropolis;
extern int g_pausePulseLastFrame_Metropolis;
extern int vaGSFrame_Metropolis;
extern void soundPlayGlobalDefinition_Metropolis(int, int, void *);
extern void func_0x00193d50(int);
extern void gfxWaitFrameDmaMask_Metropolis(int);
extern void renderSelectDisplayBackend_Metropolis(void);
extern void renderInitGsDisplayPackets_Metropolis(int, int, int, int);
extern unsigned int vaColorLerpFunc_Metropolis(float, unsigned int, unsigned int);
extern void vaWidgetSetColor_Metropolis(int, unsigned int);
extern void vaWidgetSetScale_Metropolis(int, float, float);
extern volatile int vaWidgetSetTextFontMode_Metropolis(int, int);
extern const char *vaUiMsgStringFunc_Metropolis(int);
extern void uiMeasurePreloadedImageMenuString_Metropolis(const char *, void *, void *);
extern int uiPreloadedImageMenuTextWidgetId_Metropolis(void *, int, int);
void uiTogglePauseVisualSecondaryFlag_Metropolis(unsigned int bits);
void uiTogglePauseVisualWidescreen_Metropolis(unsigned int bits);
void uiRefreshPauseVisualPreview_Metropolis(void);
void uiAdjustPauseSlider_Metropolis(int *value, unsigned int bits);
void uiAdjustPauseVisualLeftSlider_Metropolis(unsigned int bits);
void uiAdjustPauseVisualRightSlider_Metropolis(unsigned int bits);
void uiAdvancePausePulse_Metropolis(void);
void uiApplyPausePulseColor_Metropolis(int widgetId);
void uiSetPreloadedImageMenuCellScale_Metropolis(void *source, int column, int row, float x, float y);
void uiMeasurePreloadedImageMenuMessage_Metropolis(int messageId, void *scale, void *width);
void uiCenterPreloadedImageMenuOnSelection_Metropolis(void *source, int selection);
void uiSetPreloadedImageMenuColumnVisible_Metropolis(void *source, int column, int visible)
{
  unsigned char *s = (unsigned char *) source;
  int i = 0;
  while (i < ((*((int *) (s + 0x10))) + 2))
  {
    vaWidgetSetTextFontMode_Metropolis(uiPreloadedImageMenuTextWidgetId_Metropolis(source, column, i), visible);
    ++i;
  }

}

void uiAccumulatePreloadedImageMenuScrollDelta_Metropolis(void *source);
void uiCommitPreloadedImageMenuScrollDelta_Metropolis(void *source);
