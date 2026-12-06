/* Menu handle callback dispatch table.
 *
 * Every call site loads the handle with `lw $a0, 0xDC($v0)` and discards $v0
 * afterwards, so each entry takes the menu handle and returns void. The handle
 * stores its five optional callbacks at +4, +8, +0xC, +0x10 and +0x14; each
 * slot is null-checked before dispatch.
 */

typedef void (*uiMenuCallback_t)(void *);

void uiInvokeMenuEnterCallback_Metropolis(void *handle) {
    uiMenuCallback_t f = *(uiMenuCallback_t *)((char *)handle + 0x4);
    if (f) f(handle);
}

void uiInvokeMenuExitCallback_Metropolis(void *handle) {
    uiMenuCallback_t f = *(uiMenuCallback_t *)((char *)handle + 0x8);
    if (f) f(handle);
}

void uiInvokeMenuUpdateCallback_Metropolis(void *handle) {
    uiMenuCallback_t f = *(uiMenuCallback_t *)((char *)handle + 0xC);
    if (f) f(handle);
}

void uiInvokeMenuPreRenderCallback_Metropolis(void *handle) {
    uiMenuCallback_t f = *(uiMenuCallback_t *)((char *)handle + 0x10);
    if (f) f(handle);
}

void uiInvokeMenuPostRenderCallback_Metropolis(void *handle) {
    uiMenuCallback_t f = *(uiMenuCallback_t *)((char *)handle + 0x14);
    if (f) f(handle);
}
