// shelf-compile-profile: g8_opt_stack_ps2eeas

int func_0045D4A8(unsigned char *widget, int *x, int *y)
{
    int width = *(int *)(widget + 88);
    int height = *(int *)(widget + 92);

    if ((widget[96] ^ 1) & 1) {
        if (!(*(int *)(widget + 96) & 2))
            *y -= height >> 1;
    }
    if (!(*(int *)(widget + 96) & 4)) {
        if (*(int *)(widget + 96) & 8)
            *x -= width;
        else
            *x -= width >> 1;
    }
    return 0;
}
