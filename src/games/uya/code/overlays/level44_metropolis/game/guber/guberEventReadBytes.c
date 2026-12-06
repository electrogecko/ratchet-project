/* shelf-compile-profile: g8_opt_stack_fast */
extern void memCopy_Metropolis(void *dst, const void *src, int size);

void guberEventReadBytes_Metropolis(unsigned char *e, void *dst, int n)
{
    memCopy_Metropolis(dst, (char *)e + 0x0C + e[0x54], n);
    e[0x54] = (unsigned char)(e[0x54] + n);
}
