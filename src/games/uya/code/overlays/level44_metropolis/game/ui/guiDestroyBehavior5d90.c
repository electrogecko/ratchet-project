// shelf-compile-profile: g8_opt_stack_nosplit_ps2eeas

extern const unsigned char D_00245D90[];
extern void cppOperatorDeleteNoop_Metropolis(void *obj);

void func_004DC908(unsigned char *obj, int flags)
{
    *(const void **)(obj + 8) = D_00245D90;
    if (flags & 1)
        cppOperatorDeleteNoop_Metropolis(obj);
}
