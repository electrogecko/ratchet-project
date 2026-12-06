/* Clears the widget id map and its scan state, returning the map.
 *
 * Built with the packed-frame profile (see PER_FILE_PROFILES in the build
 * script): retail preserves $16 and $31 in a 16-byte frame, which the shared
 * profile builds as 32.
 */

extern void uiClearWidgetIdMapHeadPointer_Metropolis(void *a0);
extern void uiClearWidgetIdMap_Metropolis(void *a0);

void *uiInitWidgetIdMap_Metropolis(void *a0) {
    uiClearWidgetIdMapHeadPointer_Metropolis(a0);
    uiClearWidgetIdMap_Metropolis(a0);
    return a0;
}
