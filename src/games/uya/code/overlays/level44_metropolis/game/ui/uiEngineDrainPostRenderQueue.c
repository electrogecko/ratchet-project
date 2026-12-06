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
extern unsigned char g_uiFrameCounterPaused_Metropolis;
extern int g_uiFrameCounter_Metropolis;
extern int g_renderWideLayoutEnabled_Metropolis;
extern unsigned char D_2493D0[];
extern void *uiInitEngineState_Metropolis(void);
typedef void (*UiNoArgCallback)(void);
typedef void (*UiProviderFrameCallback)(void *provider);
int uiAddFrameCounterWrap(int value, unsigned int amount);
void uiAdvanceFrameCounter_Metropolis(void);
int uiRegisterProviderSlot_Metropolis(void *engine, int slotIndex, void *provider);
void uiEngineBroadcastProviderCallbacks_Metropolis(void *engine);
void uiEngineDrainPostRenderQueue_Metropolis(void *engine)
{
  int index = 0;
  int new_var;
  new_var = 0x64;
  while (index < (*((int *) ((*((unsigned char **) (((unsigned char *) engine) + 0x04))) + 0x74))))
  {
    unsigned char *state = *((unsigned char **) (((unsigned char *) engine) + 0x04));
    UiNoArgCallback callback = *((UiNoArgCallback *) ((state + new_var) + (index * 4)));
    if (callback != 0)
    {
      callback();
      state = *((unsigned char **) (((unsigned char *) engine) + 0x04));
      *((UiNoArgCallback *) ((state + new_var) + (index * 4))) = 0;
    }
    index++;
  }

  *((int *) ((*((unsigned char **) (((unsigned char *) engine) + 0x04))) + 0x74)) = 0;
}

void uiEngineDrainPreRenderQueue_Metropolis(void *engine);
void uiEngineBroadcastProviderFrameCallbacks_Metropolis(void);
void uiEngineDrainPostRenderCallbacks_Metropolis(void);
void uiEngineDrainPreRenderCallbacks_Metropolis(void);
