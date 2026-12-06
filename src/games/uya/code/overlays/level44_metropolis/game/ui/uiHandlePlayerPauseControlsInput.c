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
s32 uiHandlePlayerPauseControlsInput_Metropolis(s32 arg0)
{
  s32 temp_s2;
  s32 temp_v0;
  s32 var_v0;
  temp_s2 = uiGetActiveGroupIndex_Metropolis();
  temp_v0 = uiGetPauseControlsInputBits_Metropolis();
  uiAdjustPauseControlsSensitivity_Metropolis(temp_v0);
  var_v0 = temp_v0 & 0xA040;
  if (var_v0)
  {
    return uiApplyPauseControlsSelection_Metropolis(arg0);
  }
  if (temp_v0 & 0x900)
  {
    soundPlayGlobalDefinition_Metropolis(4, 0, 0);
    uiSetMissionDefGroupFlagAndClearPendingSelection_Metropolis(uiGetActiveGroupIndex_Metropolis(), 0);
    uiSetPlayerActiveFlag_Metropolis(uiGetActiveGroupIndex_Metropolis(), 0);
    return uiResetMenuHandleState_Metropolis(arg0);
  }
  var_v0 = temp_v0 & 0x910;
  if (var_v0 != 0)
  {
    soundPlayGlobalDefinition_Metropolis(4, 0, 0);
    uiQueueHandleInActiveGroupSlot_Metropolis(uiGetPlayerPauseOptionsMenuHandle_Metropolis(temp_s2));
    var_v0 = uiResetMenuHandleState_Metropolis(arg0);
  }
  return var_v0;
}
