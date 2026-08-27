void uiWidgetSetBaseSize_Metropolis(char *p, float x, float y) {
  *(volatile float*)(p + 28) = y;
  *(volatile float*)(p + 24) = x;
}
