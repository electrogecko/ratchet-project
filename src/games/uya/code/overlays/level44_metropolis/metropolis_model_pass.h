#ifndef UYA_METROPOLIS_MODEL_PASS_H
#define UYA_METROPOLIS_MODEL_PASS_H

extern unsigned int *D_00249150;
extern void gfxBuildDynamicModelPassPackets_Metropolis(void);
extern void gfxEmitWorldGifStatePacket_Metropolis(void);

static inline void linkModelPass(unsigned int **head, unsigned int **link)
{
    /* Reserve the tag that skips this pass on the main chain. */
    *link = D_00249150;
    D_00249150 += 4;
    (*head)[0] = 0x20000000;
    (*head)[1] = (unsigned int)D_00249150;
    (*head)[2] = 0;
    (*head)[3] = 0;

    gfxBuildDynamicModelPassPackets_Metropolis();
    gfxEmitWorldGifStatePacket_Metropolis();

    /* Return to the descriptor following the pass entry. */
    {
        register unsigned int *tail __asm__("$3") = D_00249150;
        tail[0] = 0x20000000;
    }
    D_00249150[1] = (unsigned int)((*head) + 4);
    D_00249150[2] = 0;
    D_00249150[3] = 0;
    D_00249150 += 4;

    /* Both builders can advance the cursor. Fill the reserved tag last. */
    (*link)[0] = 0x20000000;
    (*link)[1] = (unsigned int)D_00249150;
    (*link)[2] = 0;
    (*link)[3] = 0;
}

#endif
