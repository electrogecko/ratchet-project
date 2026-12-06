/* shelf-compile-profile: opt_stack */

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
void guiBehaviorSetTargetAnim_Metropolis(void *arg0, s32 arg1)
{
  int new_var2;
  s32 temp_a0;
  s32 *new_var;
  s32 temp_a1;
  new_var = &(*((s32 *) (((s8 *) arg0) + 0x20)));
  temp_a1 = *((s32 *) (((s8 *) arg0) + 4));
  if (arg1 != temp_a1)
  {
    temp_a0 = *new_var;
    new_var2 = 0;
    if ((temp_a0 != new_var2) && ((*((u8 *) (((s8 *) arg0) + 0x15))) == new_var2))
    {
      guiArenaFreeBlock_Metropolis(temp_a0, temp_a1);
 do { } while (new_var2);
      *((u8 *) (((s8 *) arg0) + 0x15)) = 1U;
    }
    *((s32 *) (((s8 *) arg0) + 4)) = arg1;
  }
}
