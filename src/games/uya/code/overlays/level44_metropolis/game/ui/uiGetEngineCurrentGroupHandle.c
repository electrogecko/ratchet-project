/* shelf-compile-profile: shared */

struct UiEngineGroupBuffer {
    int pad[5];
    int currentGroupIndex;
};

struct UiEngine {
    int pad;
    struct UiEngineGroupBuffer *groupBuffer;
};

int uiGetEngineCurrentGroupHandle_Metropolis(struct UiEngine *engine)
{
    struct UiEngineGroupBuffer *groupBuffer = engine->groupBuffer;

    if (groupBuffer != 0)
    {
        return *(int *)((int)groupBuffer + (groupBuffer->currentGroupIndex << 2));
    }
    return 0;
}
