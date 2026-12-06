/* shelf-compile-profile: g8_opt_stack */

#include "uya_overlay_types.h"

typedef struct WidgetIdScanIter {
    unsigned int current;
    unsigned int max;
    unsigned int min;
    void *userdata;
    int (*callback)(void *userdata, unsigned int id);
} WidgetIdScanIter;

int uiWidgetIdScanAdvance_Metropolis(WidgetIdScanIter *it, int count)
{
    int hit = 0;
    while (count > 0) {
        unsigned int next;
        count--;
        hit |= (it->callback(it->userdata, it->current) != 0);
        next = it->current + 1;
        it->current = next;
        it->current = (next > it->max) ? it->min : next;
    }
    return hit;
}
