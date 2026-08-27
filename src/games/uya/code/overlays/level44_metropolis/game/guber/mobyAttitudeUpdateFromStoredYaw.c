extern void mobyAttitudeUpdateController_Metropolis(void *a0, void *a1, float a2);
void mobyAttitudeUpdateFromStoredYaw_Metropolis(void *a0) {
    void *p = (char*)a0+16;
    float f = *(float*)((char*)a0+248);
    mobyAttitudeUpdateController_Metropolis(a0, p, f);
}
