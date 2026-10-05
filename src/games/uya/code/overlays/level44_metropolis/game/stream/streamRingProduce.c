/* shelf-compile-profile: g0 */
#include "uya_overlay_types.h"

typedef struct StreamRing {
    char data[0x50000];
    int writePos;
    int used;
    int capacity;
} StreamRing;

void streamRingProduce_Metropolis(StreamRing *ring, int count) {
    int free = ring->capacity - ring->used;
    if (count < free) {
        free = count;
    }
    ring->writePos += free;
    ring->used += free;
    ring->writePos = ring->writePos % ring->capacity;
}

int streamRingGetUsedSpan_Metropolis(StreamRing *ring, void **outRead) {
    int used = ring->used;
    if (used != 0) {
        *outRead = ring->data + ((ring->writePos - used + ring->capacity) % ring->capacity);
    }
    return ring->used;
}

int streamRingConsume_Metropolis(StreamRing *ring, int count, int unused) {
    int used = ring->used;
    unused = used;
    if (count < used) {
        used = count;
    }
    unused -= used;
    ring->used = unused;
    return used;
}
