void uiWidgetSetBasePosition_Metropolis(char *p, float x, float y) {
  *(volatile float*)(p + 20) = y;
  *(volatile float*)(p + 16) = x;
}
