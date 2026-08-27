extern char g_scratch;

void levelStreamFadeVisualPreHookNoop_Metropolis(void) {}

void *levelGetScratchRenderBufferBase_Metropolis(int index) { return &g_scratch; }
