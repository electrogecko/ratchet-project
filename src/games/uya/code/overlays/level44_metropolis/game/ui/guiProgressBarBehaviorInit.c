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
extern unsigned char g_guiAssertFile2[];
extern unsigned char g_guiAssertBlendMsg[];
extern void assertFail(const void *file, int line, const void *message);
extern unsigned int vaColorLerpFunc_Metropolis(unsigned int a, unsigned int b, float t);
extern void guiArenaFreeBlock_Metropolis(void *arena, void *block);
extern void guiAnimBehaviorCtor_Metropolis(void *o, int word1c, void *arena);
void guiComputeBehaviorBlendWeights_Metropolis(float t, float *out);
void guiLerpRgbaVector_Metropolis(float t, unsigned int *out, unsigned int *a, unsigned int *b);
void guiBehaviorSetTargetAnim_Metropolis(void *behaviour, void *anim);
void guiProgressBarBehaviorInit_Metropolis(void *behaviour, int word30, int byte28, int ctorWord1c, void *arena)
{
  char *b = (char *) behaviour;
  guiAnimBehaviorCtor_Metropolis(behaviour, ctorWord1c, arena);
  *((int *) (b + 0x30)) = word30;
  *((unsigned char *) (b + 0x28)) = (unsigned char) byte28;
  *((int *) (b + 0x34)) = 100;
  *((unsigned int *) (b + 0x38)) = 0x80000000u;
}
