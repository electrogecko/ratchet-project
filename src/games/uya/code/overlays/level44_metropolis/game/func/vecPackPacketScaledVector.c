/* shelf-compile-profile: shared */

void vecPackPacketScaledVector_Metropolis(float *v, unsigned int *out) {
    int x = (int)(v[0] * 2.0f);
    int y = (int)(v[1] * 2.0f);
    int z = (int)v[2];
    *out = (x << 21) | ((y & 0x7ff) << 10) | (z & 0x3ff);
}
