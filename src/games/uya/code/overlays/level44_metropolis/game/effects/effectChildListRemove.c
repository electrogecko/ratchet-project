extern void *D_00249710[16];
extern int D_00249750;
void effectChildListRemove_Metropolis(void *item)
{
    int i, n = D_00249750;
    i = 0;
    do {
        if (D_00249710[i] == item) {
            D_00249710[i] = 0;
            n--;
            break;
        }
    } while (++i < 16);
    D_00249750 = n;
}
