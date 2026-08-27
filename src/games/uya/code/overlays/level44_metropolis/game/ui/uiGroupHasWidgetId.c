extern int uiFindWidgetByIdInGroup_Metropolis(void);

int uiGroupHasWidgetId_Metropolis(void *group, int widgetId) { return uiFindWidgetByIdInGroup_Metropolis() != 0; }

void *uiClearGroupHandlePointer_Metropolis(void *p) { *(int*)p = 0; return p; }
