extern void t_194cf8(int mode, int backendContext);
extern int g_20xxxx_a[]; /* 0x1f852c */

/* soundInitBackend  9 instructions
 * contract : () -> void; initializes backend mode 2 with the current sound context
 * confidence: high -- the existing matchable overlay C and raw call sequence agree
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void soundInitBackend_Metropolis(void)
{
    t_194cf8(2, g_20xxxx_a[0]);
}
