/* shelf-compile-profile: shared */

extern void *g_vaDrawFunctionFns_Metropolis[64];
extern void *g_vaDrawFunctionArgs_Metropolis[64];

void vaRegisterDrawFunction_Metropolis(void *fn, void *arg) {
    int n = *(int *)0x0024808c;
    if (n < 64) {
        g_vaDrawFunctionFns_Metropolis[n] = fn;
        g_vaDrawFunctionArgs_Metropolis[n] = arg;
        *(int *)0x0024808c = n + 1;
    }
}
