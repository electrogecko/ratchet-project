extern void *D_00249860[16];
extern int D_002498A0;
void attachedMoby10adListRemove_Metropolis(void *item)
{
    int i, n = D_002498A0;
    i = 0;
    do {
        if (D_00249860[i] == item) {
            D_00249860[i] = 0;
            n--;
            break;
        }
    } while (++i < 16);
    D_002498A0 = n;
}
