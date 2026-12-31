/* The first probe reads table[59] directly. The loop uses the same
 * table through the overlay GP. See the per-file compile profile. */
extern unsigned char D_00244EB0[60];

int levelStreamNormalizeLevelIndex_Metropolis(int level)
{
    int index;

    if (level >= 100) {
        for (index = 59; index >= 0; index--) {
            int base = D_00244EB0[index];

            if (level >= base && base) {
                level -= base;
                break;
            }
        }
    }
    return level;
}
