// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
typedef int qword __attribute__((mode(TI)));
extern char *vaMobyCreateFunc_Metropolis(int, int);

char *effectOClass03efCreate_Metropolis(float *pos, int a1)
{
    char *m = vaMobyCreateFunc_Metropolis(0x3EF, 0x80);
    if (m != 0)
    {
        *(unsigned char *)(m + 0x30) = 0xFF;
        *(unsigned short *)(m + 0x34) |= 0x41;
        if (pos[0] < 2.0f || pos[0] > 1021.0f ||
            pos[1] < 2.0f || pos[1] > 1021.0f ||
            pos[2] < 2.0f || pos[2] > 1021.0f)
        {
            *(int *)(m + 0x1C) = 0;
            *(float *)(m + 0x10) = 10.0f;
            *(float *)(m + 0x14) = 10.0f;
            *(float *)(m + 0x18) = 10.0f;
        }
        else
        {
            *(qword *)(m + 0x10) = *(qword *)pos;
        }
        *(unsigned char *)(m + 0xBC) = a1;
    }
    return m;
}
