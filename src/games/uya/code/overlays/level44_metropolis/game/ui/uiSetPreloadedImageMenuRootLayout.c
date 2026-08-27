void uiSetPreloadedImageMenuRootLayout_Metropolis(volatile char *p, float x, float y, float w, float h) {
  *(volatile float*)(p + 136) = h;
  *(volatile float*)(p + 124) = x;
  *(volatile float*)(p + 128) = y;
  *(volatile float*)(p + 132) = w;
}
