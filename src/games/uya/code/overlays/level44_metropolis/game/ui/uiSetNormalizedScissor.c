/* shelf-compile-profile: opt_stack_nosplit */
typedef float f32;
extern f32 D_00245DB8;
extern f32 D_00245DBC;
void vaSetScissor_Metropolis(int, int, int, int);
void uiSetNormalizedScissor_Metropolis(f32 f12, f32 f13, f32 f14, f32 f15) {
    f32 sx = D_00245DB8;
    f32 sy = D_00245DBC;
    vaSetScissor_Metropolis((int)(f12 * sx), (int)(f14 * sx), (int)(f13 * sy), (int)(f15 * sy));
}
