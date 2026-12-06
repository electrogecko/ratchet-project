void playerSetTweaker2GainDamp_Metropolis(char *p, float x, float y) {
  *(volatile float*)(p + 2408) = y;
  *(volatile float*)(p + 2404) = x;
}
