/* shelf-compile-profile: shared */
void *family2ObjectAllocQueuedPacket_Metropolis(void **arg0) {
    unsigned char *cur = *(unsigned char **)0x2495E0;
    if (cur != 0) {
        unsigned char *next = *(unsigned char **)(cur + 0x84);
        if (next != 0) {
            *(unsigned char **)0x2495E0 = next;
            *(int *)(next + 0x80) = 0;
            *(int *)(cur + 0x80) = 0;
            *(void **)(cur + 0x84) = *arg0;
            if (*arg0 != 0) {
                *(unsigned char **)((unsigned char *)*arg0 + 0x80) = cur;
            }
            *arg0 = cur;
            return cur;
        }
    }
    return 0;
}
