extern unsigned char D_2493D0[];
extern void *uiInitEngineState_Metropolis(void);
extern void uiEngineDrainPostRenderQueue_Metropolis(void *engine);
extern void uiEngineDrainPreRenderQueue_Metropolis(void *engine);

#include "uya_overlay_types.h"


void uiEngineDrainPostRenderCallbacks_Metropolis(void)
{
    void *engine = D_2493D0;
    if (*(void **)((char *)engine + 4) == 0) {
        engine = uiInitEngineState_Metropolis();
    }
    uiEngineDrainPostRenderQueue_Metropolis(engine);
}

#include "uya_overlay_types.h"


void uiEngineDrainPreRenderCallbacks_Metropolis(void)
{
    void *engine = D_2493D0;
    if (*(void **)((char *)engine + 4) == 0) {
        engine = uiInitEngineState_Metropolis();
    }
    uiEngineDrainPreRenderQueue_Metropolis(engine);
}
