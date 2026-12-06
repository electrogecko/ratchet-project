int streamDecodeWorkQueueIsEmpty_Metropolis(char *p) {
  return *(int*)(p + 12) == 0;
}
