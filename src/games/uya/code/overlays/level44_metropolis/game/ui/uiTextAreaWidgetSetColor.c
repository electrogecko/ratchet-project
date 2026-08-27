void uiTextAreaWidgetSetColor_Metropolis(char *p, int val) {
  char *sub = *(char**)(p + 44);
  *(int*)(sub + 52) = val;
}
