// shelf-compile-profile: g8_opt_stack_fpu2_ps2eeas_g8

typedef struct { int index[3]; } AxisCycle;
extern AxisCycle D_002433A8;

/* Convert the upper 3 by 3 rotation matrix to an XYZW quaternion. */
void func_00479FE0(float *q, const float *m)
{
    AxisCycle cycle = D_002433A8;
    float mat[3][3];
    float trace = m[0] + m[5] + m[10];
    float s;
    int i, j, k;

    if (trace > 0) {
        __asm__("sqrt.s %0,%1" : "=f"(s) : "f"(trace + 1));
        q[3] = s * 0.5f;
        s = 0.5f / s;
        q[0] = (m[9] - m[6]) * s;
        q[1] = (m[2] - m[8]) * s;
        q[2] = (m[4] - m[1]) * s;
    } else {
        mat[0][0] = m[0];
        mat[0][1] = m[1];
        mat[0][2] = m[2];
        mat[1][0] = m[4];
        mat[1][1] = m[5];
        mat[1][2] = m[6];
        mat[2][0] = m[8];
        mat[2][1] = m[9];
        mat[2][2] = m[10];

        /* Select the largest diagonal to avoid a small divisor. */
        i = 0;
        if (mat[1][1] > mat[0][0])
            i = 1;
        if (mat[2][2] > mat[i][i])
            i = 2;
        j = cycle.index[i];
        k = cycle.index[j];
        __asm__("sqrt.s %0,%1" : "=f"(s) : "f"(mat[i][i] - (mat[j][j] + mat[k][k]) + 1));
        q[i] = s * 0.5f;
        if (s != 0)
            s = 0.5f / s;
        q[3] = (mat[k][j] - mat[j][k]) * s;
        q[j] = (mat[j][i] + mat[i][j]) * s;
        q[k] = (mat[k][i] + mat[i][k]) * s;
    }
}
