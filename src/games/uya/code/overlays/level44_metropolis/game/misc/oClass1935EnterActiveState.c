/* shelf-compile-profile: g8_o1_opt_stack */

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
extern int D_242A94;
extern int D_241298;
extern int D_1A5F78;
extern float D_2477C0;
extern unsigned int D_2477B8[];
extern unsigned char *vaBEGIN_MOBY_PTR_Metropolis;
extern unsigned char *mobyDynamicEnd_Metropolis;
extern void mobyTerrainInstancePlaceOnce_Metropolis(Moby *moby, int instanceGroup);
extern void mobySetStateAndRememberPrevious_Metropolis(void *moby, int state, int previousState);
extern void vaMobyDeleteFunc_Metropolis(void *moby);
extern void *vaMobyCreateFunc_Metropolis(int oClass, int pvarBytes);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(void *moby);
extern void *guberEventCreateForMoby_Metropolis(void *moby, int type, int arg2, int durationTicks);
extern void guberEventWriteBytes_Metropolis(void *event, const void *source, int size);
void oClass1935EnterActiveState_Metropolis(Moby *moby)
{
  unsigned char new_var;
  new_var = moby->state;
  if (new_var == 0)
  {
    mobyTerrainInstancePlaceOnce_Metropolis(moby, -1);
    mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
  }
}

void oClass1935DeleteForLocalPlayerSlot_Metropolis(Moby *moby);
void oClass1935QueueStateGuberEvent_Metropolis(Moby *moby, int stateValue, int forceReset, int durationTicks, float stateScalar);
void oClass1935QueuePlayerClaimGuberEvent_Metropolis(Moby *moby, int playerIndex);
Moby *oClass1935CreateForPlayer_Metropolis(void *playerPointer);
