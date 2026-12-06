void uiTextAreaWidgetSetDropShadowOffset_Metropolis(char *p, float v) {
  char *sub = *(char**)(p + 44);
  *(volatile float*)(sub + 68) = v;
  *(volatile int*)(p + 52) = 0;
  *(volatile char*)(p + 48) = 0;
}
