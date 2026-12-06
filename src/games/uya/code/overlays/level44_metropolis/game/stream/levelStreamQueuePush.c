/* shelf-compile-profile: shared */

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
typedef struct LevelStreamQueueEntry
{
  int levelId;
  int requestKind;
} LevelStreamQueueEntry;
typedef struct LevelStreamQueue
{
  int field00;
  int field04;
  LevelStreamQueueEntry entries[10];
  int writeIndex;
  int readIndex;
  int count;
  unsigned char pendingUiByte;
  unsigned char reserved65[3];
  int pushMode;
  signed char dispatchLocked;
} LevelStreamQueue;
extern unsigned int g_levelVisitedMap_Metropolis[];
extern int g_modeCurrentGameplayMode_Metropolis;
extern unsigned char g_levelIndexBoundaryTable_Metropolis[59];
extern unsigned char g_levelIndexTerminalBoundary_Metropolis;
extern void func_0x0011d534(void *dst, int value, int bytes);
extern void levelStreamQueueInitWrapper_Metropolis(void *queue);
extern int vaModeRequestChange_Metropolis(int mode, int push, int argA, int argB, unsigned char *ackFlag);
int levelStreamQueuePop_Metropolis(void *queue, int *outLevelId, int *outRequestKind);
void levelStreamQueueMarkQueuedLevelsVisited_Metropolis(void *queue);
void levelStreamQueueInit_Metropolis(void *queuePtr);
int levelStreamQueuePop_Metropolis(void *queuePtr, int *outLevelId, int *outRequestKind);
int levelStreamQueuePush_Metropolis(void *queuePtr, int levelId)
{
  LevelStreamQueue *queue = (LevelStreamQueue *) queuePtr;
  int next;
  if ((queue->count == 10) || (((unsigned long) queue->dispatchLocked) != 0))
  {
    return 0;
  }
  queue->entries[queue->writeIndex].levelId = levelId;
  queue->entries[queue->writeIndex].requestKind = levelId >= 100;
  next = queue->writeIndex + 1;
  if (next == 10)
  {
    next = 0;
  }
  ++queue->count;
  queue->writeIndex = next;
  return 1;
}

void levelStreamQueueMarkQueuedLevelsVisited_Metropolis(void *queuePtr);
void levelStreamQueueFlushAndInit_Metropolis(void *queuePtr);
int levelStreamQueueDispatchNext_Metropolis(void *queuePtr);
int levelStreamNormalizeLevelIndex_Metropolis(int levelIndex);
