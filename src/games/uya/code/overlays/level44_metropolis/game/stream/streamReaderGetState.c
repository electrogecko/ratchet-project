int streamReaderGetState_Metropolis(char *p) { return *(int*)(p + 168); }

int streamReaderSetState_Metropolis(char *p, int val) {
  int old = *(int*)(p + 168);
  *(int*)(p + 168) = val;
  return old;
}
