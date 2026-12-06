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
extern void matrixFromEuler4x4_Metropolis(float *out, const float *euler);
extern void matrixMultiply4x4_Metropolis(float *out, const float *a, const float *b);
extern void matrixExtractEulerLikeRotation_Metropolis(const float *m, float *outEuler);
void mobyRotateStoredEulerFrame_Metropolis(Moby *m, float x, float y, float z);
extern void vaMobyDeleteFunc_Metropolis(void *moby);
void mobyVisualCloneDeleteSlots_Metropolis(void *record)
{
  unsigned char *r = (unsigned char *) record;
  int i;
  if ((*((int *) (r + 0x14C))) == 0)
  {
    return;
  }
  for (i = 0; i < (*((int *) (r + 0x148))); i++)
  {
    void **slots = (void **) (r + 0x120);
    if (slots[i] != 0)
    {
      vaMobyDeleteFunc_Metropolis(slots[i]);
      slots[i] = 0;
    }
  }

  *((int *) (r + 0x14C)) = 0;
}

extern void **mobyCallOClassHelper18_Metropolis(int oClass, int a, int b);
int mobyCallOClass09bbHelper18_Metropolis(int a0, int a1, int a2, int a3, int t0);
extern void mobyAnimLayerAdvanceAndBuildPose_Metropolis(void *owner, void *layer);
void mobyAnimLayerStartDirect_Metropolis(void *owner, void *layer, unsigned char a, unsigned char b, int durationFrames, int buildFirst);
extern void memFill32_Metropolis(void *dst, unsigned int value, int bytes);
void mobyDetachManipulator_Metropolis(void *owner, void *node);
void mobyAttachManipulator_Metropolis(Moby *owner, int index, void *node);
void mobyDetachAndClearManipulatorSlot_Metropolis(Moby *owner, void **slot);
