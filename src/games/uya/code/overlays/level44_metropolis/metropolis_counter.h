#ifndef UYA_METROPOLIS_COUNTER_H
#define UYA_METROPOLIS_COUNTER_H

/* Use the same PCCR setting both at initialization and while sampling.
 * The EE code constructs it from 0x80000 and the signed 0x200 offset. */
static inline void selectCounterMode(void)
{
    register unsigned int mode __asm__("$3") = 0x80000u;
    __asm__ ("addi %0,%0,0x200" : "+r"(mode));
    __asm__ volatile ("mtps %0,0" : : "r"(mode) : "memory");
}

static inline unsigned int sampleCounter(int index)
{
    register unsigned int saved __asm__("$4");
    unsigned int count;

    __asm__ volatile ("mfps %0,0" : "=r"(saved));
    selectCounterMode();
    if (index == 0) {
        __asm__ volatile ("mfpc %0,0" : "=r"(count));
        __asm__ volatile ("mtpc $0,0");
    } else {
        /* The second counter has an idle issue slot after the PCCR write. */
        __asm__ volatile ("nop\n\tmfpc %0,1" : "=r"(count));
        __asm__ volatile ("mtpc $0,1");
    }
    __asm__ volatile ("sync.p" : : : "memory");
    __asm__ volatile ("mtps %0,0" : : "r"(saved) : "memory");
    return count;
}

#endif
