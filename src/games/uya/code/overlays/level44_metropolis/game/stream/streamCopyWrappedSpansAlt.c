/* shelf-compile-profile: g8_opt_stack */
typedef unsigned char u8;

extern void func_11D380(u8 *, u8 *, int);

int streamCopyWrappedSpansAlt_Metropolis(u8 *dst0, int dst0Len, u8 *dst1, int dst1Len,
                                         u8 *src0, int src0Len, u8 *src1, int src1Len) {
    if (dst0Len + dst1Len < src0Len + src1Len) {
        return 0;
    }
    if (src0Len >= dst0Len) {
        func_11D380(dst0, src0, dst0Len);
        func_11D380(dst1, src0 + dst0Len, src0Len - dst0Len);
        func_11D380(dst1 + src0Len - dst0Len, src1, src1Len);
    } else if (src1Len >= dst0Len - src0Len) {
        func_11D380(dst0, src0, src0Len);
        func_11D380(dst0 + src0Len, src1, dst0Len - src0Len);
        func_11D380(dst1, src1 + dst0Len - src0Len, src1Len - (dst0Len - src0Len));
    } else {
        func_11D380(dst0, src0, src0Len);
        func_11D380(dst0 + src0Len, src1, src1Len);
    }
    return src0Len + src1Len;
}
