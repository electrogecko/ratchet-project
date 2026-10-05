/* shelf-compile-profile: opt_stack */

/* UI Subsystem: GS TEX1 Register Default Configuration
 *
 * Emits default GS TEX1 register (0x47) configuration via VU0 macro packet.
 * Value 0x33001UL configures standard bilinear texture sampling and wrapping modes.
 */

void vaVU0_addGSRegister_Metropolis(int reg, unsigned long val);

void uiEmitDefaultTex1Register_Metropolis(void)
{
    vaVU0_addGSRegister_Metropolis(0x47, 0x33001UL);
}
