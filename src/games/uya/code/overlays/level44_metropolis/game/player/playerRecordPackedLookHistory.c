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
extern void vecTransformByMatrix4_Metropolis(float *dst, const float *src, const float *matrix);
extern float vaFastArcTan_Metropolis(float dy, float dx);
extern float vaFastSinf_Metropolis(float x);
extern float vaFastCosf_Metropolis(float x);
extern float angleAddWrapPi_Metropolis(float angle, float delta);
extern float springAngleToTarget_Metropolis(float *state, float *scratch, const float *target, float current, float a, float b, float c);
extern void vecFromSphericalAngles_Metropolis(float *dst, float yaw, float pitch);
extern void playerApplyEulerDeltaToBodyRotation_Metropolis(unsigned char *p, float dx, float dy, float dz);
extern void playerTurnTowardIdealThrust_Metropolis(unsigned char *p, int arg, float a, float b, float c);
extern int playerCanUseControlAssist_Metropolis(unsigned char *p);
extern int vaFastDecTimeShort_Metropolis(void *timer);
extern void matrixExtractEulerLikeRotation_Metropolis(const float *matrix, float *euler);
extern void vecDecodePiScaledVector_Metropolis(const float *src, float *dst);
extern void vecPackPacketScaledVector_Metropolis(const void *ctx, void *dst);
extern void playerMarkStateEventBit_Metropolis(unsigned char *p, int bit);
extern int oClass0cbeActivationCountPastLimit_Metropolis(void *obj);
extern int oClass0cbeHasActivationLatch_Metropolis(void *obj);
extern unsigned char g_netSession[];
extern unsigned char g_sessionStateEventGate;
extern int g_stateEventFrameStamp;
extern int g_stateEventNotifyClock;
extern unsigned char g_stateEventNotifySlot[];
extern unsigned char g_uiNotifyGate[];
extern unsigned char g_stateEventTable[];
extern unsigned char g_weaponUpgradeStore[];
extern void *g_oClass0cbeLink;
extern Moby *g_mobyPoolEnd;
int playerHasWeaponUpgradeBit_Metropolis(const unsigned char *p, int weaponId);
int playerResolveLinked0cbeControlUiOffset_Metropolis(const unsigned char *p);
void playerUpdateSineMotionScalar_Metropolis(unsigned char *out, float *phase, float *carry, float amplitude, float step, float bias);
void playerTurnTransformedTowardIdealThrust_Metropolis(unsigned char *p, float *scratch, float a, float b, float c);
void playerConvertThrustToMotion_Metropolis(unsigned char *p, float pitch);
void playerUpdateTurnTowardIdealThrust_Metropolis(unsigned char *p);
void playerUpdateControlAssistTimer_Metropolis(unsigned char *p);
void playerQueueStateEventNotification_Metropolis(unsigned char *p, int event);
void playerRecordPackedLookHistory_Metropolis(unsigned char *p)
{
  float euler[4];
  const unsigned char *link = *((const unsigned char * const *) (p + 0x2530));
  const unsigned char *record = *((const unsigned char * const *) (link + 0x50));
  int index;
  int count;
  if ((*((const short *) (record + 0x86))) == 33)
  {
    return;
  }
  matrixExtractEulerLikeRotation_Metropolis((const float *) (link + 0x380), euler);
  index = *((int *) (p + 0x2398));
  vecDecodePiScaledVector_Metropolis(euler, (float *) ((p + 0x2378) + (index * 4)));
  index = *((int *) (p + 0x2398));
  vecPackPacketScaledVector_Metropolis(*((const void * const *) (p + 0x2530)), (void *) ((index * 4) + (p + 0x2358)));
  ;
  count = *((int *) (p + 0x239C));
  *((int *) (p + 0x239C)) = count + 1;
  *((int *) (p + 0x2398)) = ((*((int *) (p + 0x2398))) + 1) % 8;
  if ((count + 1) >= (8 + 1))
  {
    *((int *) (p + 0x239C)) = 8;
  }
}
