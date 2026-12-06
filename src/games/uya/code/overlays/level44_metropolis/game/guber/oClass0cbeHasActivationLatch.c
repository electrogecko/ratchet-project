#include "uya_overlay_types.h"

int oClass0cbeHasActivationLatch_Metropolis(Moby *moby) {
  short oClass = *(short*)((char*)moby + 170);
  int res = 0;
  if (oClass == 3262) {
      unsigned int *pVar = (unsigned int*)moby->pVar;
      res = 0U < pVar[16];
  }
  return res;
}
