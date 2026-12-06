/* shelf-compile-profile: shared */
extern void *D_001DDD5C;

void *family2ObjectAllocOutgoingPacket_Metropolis(void) {
    unsigned char *cur = *(unsigned char **)0x2495E8;
    if (cur != 0) {
        unsigned char *next = *(unsigned char **)(cur + 0x84);
        if (next != 0) {
            unsigned char *head;
            *(unsigned char **)0x2495E8 = next;
            head = *(unsigned char **)0x2495EC;
            *(int *)(next + 0x80) = 0;
            *(int *)(cur + 0x80) = 0;
            *(unsigned char **)(cur + 0x84) = head;
            if (head != 0) {
                *(unsigned char **)(head + 0x80) = cur;
            }
            D_001DDD5C = cur;
            return cur;
        }
    }
    return 0;
}
