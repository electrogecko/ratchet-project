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
void mobySetStateAndRememberPrevious_Metropolis(Moby *m, int newState, int subState)
{
  unsigned char *p = (unsigned char *) m;
  unsigned char flags = p[0xBE] & ((unsigned char) (~0x01));
  unsigned char previous = p[0x20];
  p[0x20] = (unsigned char) newState;
  p[0x94] = previous;
  *((unsigned short *) (p + 0x96)) = 0;
  p[0xBE] = flags;
  if (subState != (-1))
  {
    p[0xBE] = (flags &= (unsigned char) (~0x02));
    p[0x95] = (unsigned char) subState;
  }
}

extern unsigned int g_mobyAnimBlendRegistryA[16];
extern unsigned int g_mobyAnimBlendRegistryB[16];
void mobyAnimBlendRegistryClear_Metropolis(void);
extern int mobyPlzcw_Metropolis(int x);
void mobyAnimGetBlendShapeRange_Metropolis(Moby *m, int *outCount, int *outShift);
extern unsigned int g_mobyClassIndex[];
int mobyHasFunctionMapForOClass_Metropolis(int oClass);
