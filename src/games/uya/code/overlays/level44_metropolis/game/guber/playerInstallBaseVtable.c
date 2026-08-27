extern int g_39d9c0[100];

void *playerInstallBaseVtable_Metropolis(void *p) {
    void *ret = p;
    *(int**)((char*)ret + 20) = g_39d9c0;
    return ret;
}
