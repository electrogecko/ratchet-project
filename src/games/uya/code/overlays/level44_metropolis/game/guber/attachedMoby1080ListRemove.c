extern void *D_002496C0[16];
extern int D_00249700;
void attachedMoby1080ListRemove_Metropolis(void *item)
{
    int i, n = D_00249700;
    i = 0;
    do {
        if (D_002496C0[i] == item) {
            D_002496C0[i] = 0;
            n--;
            break;
        }
    } while (++i < 16);
    D_00249700 = n;
}
