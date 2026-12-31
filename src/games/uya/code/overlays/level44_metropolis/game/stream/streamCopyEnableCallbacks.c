// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
// shelf-hoist-only: D_001D5C90

extern int func_139E08(int);
extern int D_001D5C90;
extern volatile int D_002492A8, D_002492AC;

void streamCopyEnableCallbacks_Metropolis(int id)
{
    while (func_139E08(0) == id && !D_001D5C90) {}
    D_002492A8 = 1;
    D_002492AC = 0;
}
