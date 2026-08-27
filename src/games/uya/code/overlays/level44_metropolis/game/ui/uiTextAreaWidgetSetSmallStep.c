void uiTextAreaWidgetSetSmallStep_Metropolis(char *p, float val) {
  char *sub = *(char**)(p + 44);
  *(float*)(sub + 80) = val;
}
