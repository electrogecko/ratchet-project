void playerSetTweaker1GainDamp_Metropolis(char *p, float x, float y) {
  *(volatile float*)(p + 2232) = y;
  *(volatile float*)(p + 2228) = x;
}
