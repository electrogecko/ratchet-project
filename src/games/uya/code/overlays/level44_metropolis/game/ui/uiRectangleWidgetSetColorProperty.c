/* shelf-compile-profile: g8_opt_stack */
extern int D_001DA5C0;

int uiRectangleWidgetSetColorProperty_Metropolis(void *arg0, int arg1) {
    if ((*(int (**)(void *, int))(*(unsigned char **)((unsigned char *)arg0 + 8) + 0x10))(arg0, D_001DA5C0) != 0) {
        *(int *)((unsigned char *)arg0 + 0x30) = arg1;
        return 1;
    }
    return 0;
}
