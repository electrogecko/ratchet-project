// shelf-compile-profile: g64_opt_stack_vu0_ps2eeas_g64
// shelf-hoist-only: D_001DBA28

typedef struct { int value, pad; } Entry;

/* ID and timestamp are adjacent words in each eight-byte slot.
 * The ID uses the overlay GP and the timestamp uses an absolute address. */
extern Entry D_001DBA28[8], D_002472BC[8];
extern struct { char pad[296]; int time; } D_001A5E50;

void func_003F7A68(int id)
{
    int i;

    /* Release only the first matching ID younger than 2000 ticks. */
    for (i = 0; i < 8; i++) {
        if (D_001DBA28[i].value == id && D_002472BC[i].value > D_001A5E50.time - 2000) {
            D_001DBA28[i].value = -1;
            return;
        }
    }
}
