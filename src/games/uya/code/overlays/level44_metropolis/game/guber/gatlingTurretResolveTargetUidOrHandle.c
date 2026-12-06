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
s32 gatlingTurretResolveTargetUidOrHandle_Metropolis(u32 arg0)
{
  s32 temp_v0;
  s32 var_s0;
  var_s0 = 0;
  if (((arg0 >> 0x18) & 0xF) == 3)
  {
    if (arg0)
    {
      var_s0 = *((s32 *) (((s8 *) vehicleChildFindByHandle_Metropolis()) + 0x2D0));
    }
    else
    {
      var_s0 = *((s32 *) (((s8 *) vehicleChildFindByHandle_Metropolis()) + 0x2D0));
    }
  }
  else
  {
    temp_v0 = vaGuberGetObjectByUID_Metropolis();
    if (temp_v0 != 0)
    {
      var_s0 = (*((s32 (**)(s32)) (((s8 *) (*((void **) (((s8 *) temp_v0) + 0x14)))) + 0x10)))(temp_v0);
    }
  }
  return var_s0;
}
