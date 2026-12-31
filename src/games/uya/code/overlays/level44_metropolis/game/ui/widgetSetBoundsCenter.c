// shelf-compile-profile: g8_opt_stack_ps2eeas

typedef struct {
    float left, top;
    float right, bottom;
} Bounds;

void func_004DD818(unsigned char *widget, const Bounds *bounds)
{
    *(float *)(widget + 0x10) = bounds->left + (bounds->right - bounds->left) * 0.5f;
    *(float *)(widget + 0x14) = bounds->top + (bounds->bottom - bounds->top) * 0.5f;
}
