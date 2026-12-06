/* shelf-compile-profile: g8_opt_stack */
extern int D_001DA680;

int uiAnimWidgetSetColorProperty_Metropolis(void *arg0, int arg1) {
    if ((*(int (**)(void *, int))(*(unsigned char **)((unsigned char *)arg0 + 8) + 0x10))(arg0, D_001DA680) != 0) {
        *(int *)((unsigned char *)arg0 + 0x38) = arg1;
        return 1;
    }
    return 0;
}
