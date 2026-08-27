void playerSetTweaker3GainDamp_Metropolis(char *p, float x, float y) {
  *(volatile float*)(p + 2584) = y;
  *(volatile float*)(p + 2580) = x;
}
