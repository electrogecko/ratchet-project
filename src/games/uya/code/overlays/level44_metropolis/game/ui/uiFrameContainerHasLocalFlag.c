int uiFrameContainerHasLocalFlag_Metropolis(char *p, int flag) {
  char *sub = *(char**)(p + 44);
  return ((unsigned char)sub[76] & flag) != 0;
}
