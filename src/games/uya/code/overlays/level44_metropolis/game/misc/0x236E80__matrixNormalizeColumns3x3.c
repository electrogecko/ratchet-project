// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
extern void vecNormalizeToLength_Metropolis(float *dst, float *src, float len);

void matrixNormalizeColumns3x3_Metropolis(float m[4][4])
{
    int col;
    for (col = 0; col < 3; col++)
    {
        float tmp[4];
        int row;
        tmp[3] = 0.0f;
        for (row = 0; row < 3; row++)
        {
            tmp[row] = m[row][col];
        }
        vecNormalizeToLength_Metropolis(tmp, tmp, 1.0f);
        for (row = 0; row < 3; row++)
        {
            m[row][col] = tmp[row];
        }
    }
}
