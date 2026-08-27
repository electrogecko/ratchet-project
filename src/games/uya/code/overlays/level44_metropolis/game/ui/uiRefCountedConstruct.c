#include "uya_overlay_types.h"

extern int g_245d90[];

void *uiRefCountedConstruct_Metropolis(void *obj)
{
    register void *v0 __asm__("$2");
    __asm__ volatile("lui %0, %%hi(g_245d90)
	addiu %0, %0, %%lo(g_245d90)" : "=r"(v0));
    *(int *)((char *)obj + 0) = 0;
    __asm__ volatile("" : : "r"(obj));
    *(void **)((char *)obj + 8) = v0;
    register void *ret __asm__("$2") = obj;
    __asm__ volatile("" : "+r"(ret));
    return ret;
}
