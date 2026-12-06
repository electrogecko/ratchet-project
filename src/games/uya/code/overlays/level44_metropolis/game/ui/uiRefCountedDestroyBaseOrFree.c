/* shelf-compile-profile: opt_stack */

/* UI Subsystem: Ref-Counted Object Destruction
 *
 * uiRefCountedDestroyBaseOrFree_Metropolis:
 *   Virtual deleting destructor for UI ref-counted base objects.
 *   Re-assigns the object's vtable pointer to the base ref-counted vtable (&D_1DA500)
 *   at offset +0x08, and if the deleting flag's bit 0 is set (flags & 1),
 *   invokes cppOperatorDeleteNoop to free the object memory.
 */

extern void *D_1DA500;
void cppOperatorDeleteNoop_Metropolis(void *self);

void uiRefCountedDestroyBaseOrFree_Metropolis(void *self, int flags);

void uiRefCountedDestroyBaseOrFree_Metropolis(void *self, int flags)
{
    *(void **)((char *)self + 8) = &D_1DA500;
    if (flags & 1) {
        cppOperatorDeleteNoop_Metropolis(self);
    }
}
