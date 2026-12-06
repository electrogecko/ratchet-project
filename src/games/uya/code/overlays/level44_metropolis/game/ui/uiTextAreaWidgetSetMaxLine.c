void uiTextAreaWidgetSetMaxLine_Metropolis(char *p, short val) {
  char *sub = *(char**)(p + 44);
  *(short*)(sub + 84) = val;
}
