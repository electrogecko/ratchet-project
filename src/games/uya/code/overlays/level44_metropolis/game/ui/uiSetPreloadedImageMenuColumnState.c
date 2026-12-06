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
s32 uiSetPreloadedImageMenuColumnState_Metropolis(void *arg0, s32 arg1, s32 arg2)
{
  s8 *new_var;
  s32 var_a1;
  s32 var_s0;
  s32 var_v0;
  var_s0 = 0;
  new_var = (s8 *) arg0;
  var_v0 = *((s32 *) (new_var + 0x14));
  if (var_v0 > 0)
  {
    var_a1 = 0;
    do
    {
      var_a1 = var_s0;
      var_s0 += 1;
      *((s32 *) (((s8 *) uiGetPreloadedImageMenuCellString_Metropolis(arg0, var_a1, arg1)) + 0x20)) = arg2;
      var_v0 = var_s0 < (*((s32 *) (((s8 *) arg0) + 0x14)));
    }
    while (var_v0 != 0);
  }
  return var_v0;
}
