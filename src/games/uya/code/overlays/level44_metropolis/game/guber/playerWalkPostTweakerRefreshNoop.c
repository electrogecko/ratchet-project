void playerWalkPostTweakerRefreshNoop_Metropolis(void *player) { }

void playerSetTweaker0GainDamp_Metropolis(char *p, float x, float y) {
  *(volatile float*)(p + 2056) = y;
  *(volatile float*)(p + 2052) = x;
}
