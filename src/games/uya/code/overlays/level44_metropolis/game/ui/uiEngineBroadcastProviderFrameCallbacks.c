#include "uya_overlay_types.h"

extern unsigned char D_2493D0[];
extern void *uiInitEngineState_Metropolis(void);
extern void uiEngineBroadcastProviderCallbacks_Metropolis(void *);

void uiEngineBroadcastProviderFrameCallbacks_Metropolis(void)
{
    void *engine = D_2493D0;
    if (*(void **)((char *)engine + 4) == 0) {
        engine = uiInitEngineState_Metropolis();
    }
    uiEngineBroadcastProviderCallbacks_Metropolis(engine);
}
