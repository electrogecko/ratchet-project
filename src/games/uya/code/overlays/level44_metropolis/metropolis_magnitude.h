#ifndef METROPOLIS_MAGNITUDE_H
#define METROPOLIS_MAGNITUDE_H

/* The EE signed negate traps on INT_MIN. GCC's abs uses subu.
 * The likely branch annuls the negate for positive inputs. */
static __inline__ int signedMagnitude(int value)
{
    __asm__ (".set noreorder\n\t"
             "blezl %0,1f\n\t"
             "neg %0,%0\n"
             "1:\n\t.set reorder" : "+r" (value));
    return value;
}

#endif
