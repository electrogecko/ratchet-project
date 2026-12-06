/* shelf-compile-profile: opt_stack */

struct Pose {
    char pad0[8];
    char hdr[8];
    char pad1[25 - 16];
    char body[1];
    char pad2[476 - 26];
    int count;
};

extern void memCopy_Metropolis(void *, void *, int);
extern float func_001369d0(float);

int compressedPoseCopyPayload_Metropolis(struct Pose *p, char *dst) {
    if (p->count != -1) {
        memCopy_Metropolis(dst, p->hdr, 8);
        dst += 8;
        memCopy_Metropolis(dst, p->body, (int)func_001369d0((float)p->count * 0.125f));
        return (int)func_001369d0((float)p->count * 0.125f) + 8;
    }
    return 0;
}
