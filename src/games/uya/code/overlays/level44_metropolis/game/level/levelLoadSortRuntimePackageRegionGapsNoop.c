// shelf-compile-profile: g8_opt_stack_norerun_eeas_loop6_g8

typedef struct { int start, tag, pad[6]; } Region;
typedef struct { float tag, gap; } Gap;

/* Retail assumes at least one populated region and a 512-row scratch limit.
 * The sorted diagnostics stay on the stack. */
void levelLoadSortRuntimePackageRegionGapsNoop_Metropolis(
    Region *data, int count, int *end)
{
    union { Gap entries[512]; float raw[1024]; } rows;
    register int n __asm__("$9") = 0;
    int i, done;
    int idx;

    if (count > 0) {
        float *value = &rows.raw[1], *tag = rows.raw;

        do {
            if (data->start) {
                *tag = data->tag;
                *value = data->start;
                n++;
                tag += 2;
                value += 2;
            }
            data++;
        } while (--count);
    }

    for (idx = 0; idx < n - 1; idx++)
        rows.entries[idx].gap = (rows.entries[idx + 1].gap - rows.entries[idx].gap) / 1024.f;
    rows.entries[n - 1].gap = (*end - rows.entries[n - 1].gap) / 1024.f;

    do {
        done = 1;
        for (i = 0; i < n - 1; i++) {
            if (rows.entries[i].gap < rows.entries[i + 1].gap) {
                float tag = rows.entries[i].tag;
                float gap = rows.entries[i].gap;

                rows.entries[i].tag = rows.entries[i + 1].tag;
                rows.entries[i].gap = rows.entries[i + 1].gap;
                rows.entries[i + 1].tag = tag;
                rows.entries[i + 1].gap = gap;
                done = 0;
            }
        }
    } while (!done);

    /* The retail routine still walks the row count after the sort. */
    if (n > 0) {
        register int k __asm__("$2") = n;

        do {
        } while (--k);
    }
}
