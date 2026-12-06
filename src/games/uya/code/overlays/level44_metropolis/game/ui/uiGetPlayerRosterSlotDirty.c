extern unsigned char __gp_arr_e5f8[1];
int uiGetPlayerRosterSlotDirty_Metropolis(int idx) {
  return __gp_arr_e5f8[idx];
}

extern char g_arr_6664[4];

void uiClearPlayerRosterSlotDirty_Metropolis(int idx) { g_arr_6664[idx] = 0; }

extern int g_1daeb0_2[2];

void uiClearPlayerRosterVisibilityState_Metropolis(int idx) { g_1daeb0_2[idx] = 0; }
