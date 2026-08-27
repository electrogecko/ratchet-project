int playerGetMoby_Metropolis(int *p) { return *(int*)(p + 0x2524/4); }

int playerGetVehicleMobyNone_Metropolis(void) { return 0; }

extern int cameraCanUsePlayerOverride_Metropolis(void *a0);

int playerCameraCanUseOverrideFromAnchor_Metropolis(void *a0) {
    char *p2 = *(char**)((char*)a0 + 9520);
    char *p3 = *(char**)(p2 + 80);
    int r = cameraCanUsePlayerOverride_Metropolis(*(void**)(p3 + 148));
    return r != 0;
}
