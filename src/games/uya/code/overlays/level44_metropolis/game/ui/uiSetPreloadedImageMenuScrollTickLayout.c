void uiSetPreloadedImageMenuScrollTickLayout_Metropolis(volatile char *p, int b, float f0, float f1, float f2) {
  p[116] = (char)b;
  *(volatile float*)(p + 112) = f0;
  *(volatile float*)(p + 164) = f1;
  *(volatile float*)(p + 160) = f2;
}
