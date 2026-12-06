/* shelf-compile-profile: shared */

void renderCommitGsDisplayRect_Metropolis(void) {
    unsigned long v = (unsigned long)*(int *)0x002405b0
        | ((unsigned long)*(int *)0x002405b4 << 12)
        | ((unsigned long)*(int *)0x002405b8 << 23)
        | ((unsigned long)*(int *)0x002405bc << 27)
        | ((unsigned long)*(int *)0x002405c0 << 32)
        | ((unsigned long)*(int *)0x002405c4 << 44);
    *(unsigned long *)(*(char **)0x00240588 + 24) = v;
}
