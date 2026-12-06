/* shelf-compile-profile: opt_stack_nosplit */
typedef struct {
    float x, y, z, w;
} Quat;

extern void quatFromAxisAngle_Metropolis(Quat *out, int axis, float angle);
extern void quatMultiply_Metropolis(Quat *out, Quat *a, Quat *b);

void quatFromEulerXYZ_Metropolis(Quat *a0, float *a1) {
    Quat qz, qy, qx;
    quatFromAxisAngle_Metropolis(&qx, 0, a1[0]);
    quatFromAxisAngle_Metropolis(&qy, 1, a1[1]);
    quatFromAxisAngle_Metropolis(&qz, 2, a1[2]);
    quatMultiply_Metropolis(a0, &qx, &qy);
    quatMultiply_Metropolis(a0, a0, &qz);
}
