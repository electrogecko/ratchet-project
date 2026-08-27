typedef unsigned int uintptr_t;
typedef struct Player { char pad[0x1a14]; unsigned char state; } Player;
typedef struct TurboSliderSub { char pad[0x2d8]; Player *player; } TurboSliderSub;
typedef struct TurboSliderUpdate { char pad[0x6d0]; TurboSliderSub *sub; } TurboSliderUpdate;
#include "uya_overlay_types.h"

int turboSliderHasActivePilot_Metropolis(Moby *moby) {
  TurboSliderUpdate *up = (TurboSliderUpdate *)moby->pVar;
  Player *player = up->sub->player;
  moby = 0;
  if (player != (void*)0) {
      moby = (Moby*)(uintptr_t)(player->state > 0);
  }
  return (int)(uintptr_t)moby;
}
