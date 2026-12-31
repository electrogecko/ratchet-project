#ifndef UYA_METROPOLIS_QUADWORD_H
#define UYA_METROPOLIS_QUADWORD_H

/* EE sq can store an aligned 16-byte zero directly. The TI memory
 * operand describes the entire write without a global memory clobber. */
typedef unsigned int UyaQuadword __attribute__((mode(TI)));

static inline void clearQuadword(void *field)
{
    __asm__ ("sq $0,%0" : "=m"(*(UyaQuadword *)field));
}

#endif
