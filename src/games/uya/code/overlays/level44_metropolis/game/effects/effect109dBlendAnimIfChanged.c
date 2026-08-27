/* Reblends the moby's anim only when the requested sequence differs from the
 * one already stored at +67.
 *
 * Built with -O1 (see PER_FILE_PROFILES in the build script). At -O2 this GCC
 * merges the guarded early return into a single exit and the function comes out
 * 36 bytes against retail's 40.
 */

extern void mobyAnimBlendToSequence_Metropolis(void);

void effect109dBlendAnimIfChanged_Metropolis(void *a0, int a1) {
    unsigned char v = *(unsigned char*)((char*)a0 + 67);
    if (v == a1) return;
    mobyAnimBlendToSequence_Metropolis();
}
