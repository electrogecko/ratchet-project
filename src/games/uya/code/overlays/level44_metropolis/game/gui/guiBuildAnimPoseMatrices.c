// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef struct { char data[22]; short parent; } Packed;
typedef struct {
    int pad;
    short joints, reserved, frames, stride;
    char tail[20];
    char *data;
} Animation;

typedef float Matrix[16];

extern void guiAnimDecodePackedPoseMatrix_Metropolis(Packed *, float *);
extern void guiAnimBlendPoseMatrix_Metropolis(float *, float *, float *, float);
extern void guiAnimBuildPoseTransform_Metropolis(float *, float *, float *, float *);
extern void matrixMultiply4x4_Metropolis(float *, float *, float *);

void guiBuildAnimPoseMatrices_Metropolis(Animation *anim, Matrix *out, float time)
{
    float next[12];
    int i, j;
    Packed *pose;
    int frame = (int)time;
    Packed *src = (Packed *)(anim->data + frame * anim->stride);
    float blend;

    for (i = 0; i < anim->joints; i++, src++)
        guiAnimDecodePackedPoseMatrix_Metropolis(src, out[i]);

    {
        float whole;

        /* Keep the integral part in the FPU through both EE conversions. */
        __asm__ ("cvt.w.s %0,%1" : "=f"(whole) : "f"(time));
        __asm__ ("cvt.s.w %0,%0" : "+f"(whole));
        blend = time - whole;
    }

    if (blend > 0.001f) {
        int nextFrame = frame + 1;

        if (nextFrame >= anim->frames)
            nextFrame = 0;
        src = (Packed *)(anim->data + nextFrame * anim->stride);
        for (i = 0; i < anim->joints; i++, src++) {
            guiAnimDecodePackedPoseMatrix_Metropolis(src, next);
            guiAnimBlendPoseMatrix_Metropolis(out[i], out[i], next, blend);
        }
    }

    pose = (Packed *)(anim->data + (int)time * anim->stride);
    for (j = 0; j < anim->joints; j++, pose++) {
        guiAnimBuildPoseTransform_Metropolis(out[j], out[j] + 4, out[j] + 8, out[j]);
        if (pose->parent >= 0)
            matrixMultiply4x4_Metropolis(out[j], out[pose->parent], out[j]);
    }
}
