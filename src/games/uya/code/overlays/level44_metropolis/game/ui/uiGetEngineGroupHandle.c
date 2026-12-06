int uiGetEngineGroupHandle_Metropolis(char *p, int idx) {
  char *arr = *(char**)(p + 4);
  char *entry = arr + idx * 4;
  return *(int*)(entry + 24);
}
