/* shelf-compile-profile: shared */

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
void modeOverlayReturnToGameplayIfReady_Metropolis(void)
{
  if (!((unsigned int) ((*((s32 *) 0x24057C)) & 0x40)))
  {
    *((s32 *) 0x240578) = 4;
  }
  return 4;
}
