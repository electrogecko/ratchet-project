// shelf-compile-profile: g8_opt_stack_vu0_nogcse_ps2eeas

typedef unsigned char u8;
typedef struct { u8 pad[72]; u8 *sequences[0]; } Model;
extern u8 *g_mobyAnimBlendOwner[16];
extern unsigned int g_mobyAnimBlendAux[16];
extern void mobyAnimTickMain_Metropolis(u8 *);

void mobyAnimBlendRegistryTick_Metropolis(void)
{
    int *age = (int *)g_mobyAnimBlendAux;
    u8 **owner = g_mobyAnimBlendOwner;

    do {
        u8 *obj = *owner;
        if (obj) {
            if ((obj[32] & 128) || obj[66] != 255) {
                *owner = 0;
            } else {
                /* Only an inactive owner at the age limit needs a sequence check. */
                if (!obj[49] && *age >= 20) {
                    u8 *seq = (*(Model **)(obj + 36))->sequences[obj[67]];
                    if (seq[19] == 255) {
                        *(float *)(obj + 68) = 1 - *(float *)(obj + 76);
                        mobyAnimTickMain_Metropolis(*owner);
                    }
                } else {
                    (*age)++;
                }
                goto next;
            }
        }
        *age = 0;
next:
        ++age;
        ++owner;
    } while ((int)age < (int)(g_mobyAnimBlendAux + 16));
}
