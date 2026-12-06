/* shelf-compile-profile: shared */

int uiTextAreaWidgetGetScalePair_Metropolis(void *self, float *outX, float *outY) {
    float *inner = *(float **)((char *)self + 0x2C);
    *outX = inner[11];
    inner = *(float **)((char *)self + 0x2C);
    *outY = inner[12];
    return 1;
}
