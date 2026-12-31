// shelf-compile-profile: g8_opt_stack_vu0_fpu2_cvtsrc_ps2eeas

typedef unsigned char u8;

typedef struct {
    u8 pad[16], count, gap[2], format, tail[8];
    void *frames[0];
} Sequence;

typedef struct {
    u8 pad[8], joints, gap[63];
    Sequence *sequences[0];
} Model;

typedef struct {
    short pad, count;
    u8 status, flags, prevRetarget, retarget;
    u8 gap[8];
    void *output;
    Model *model;
    u8 gap2[8], prevFrame, frame, prevSeq, seq;
    float time, speed, rate;
    int misc[2];
    void *prevPose, *pose;
} Layer;

extern void mobyAnimBuildRetargetedPoseBuffer_Metropolis(Layer *, int, int, void *);
extern void mobyAnimDecodeFramePoseBuffer_Metropolis(void **, void *, void *, int);
extern void func_1264E0(int);
extern void mobyAnimBuildLayerScratchPose_Metropolis(Layer *);
extern void mobyAnimBlendScratchPosePair_Metropolis(void *, void *, int, float);

void mobyAnimLayerAdvanceAndBuildPose_Metropolis(void *obj, Layer *p)
{
    Sequence *seq;
    float delta;

    p->flags = 0;
    delta = p->speed * p->rate;
    if (delta != 0.f) {
        p->time += delta;
        if (p->time > .99f && p->time < 1.01f)
            p->time = 1.f;

        while (p->time >= 1.f) {
            Sequence *previous;

            p->flags |= 1;
            p->prevFrame = p->frame;
            if (p->retarget && !p->prevRetarget)
                p->prevPose = p->pose;
            p->prevRetarget = p->retarget;
            p->prevSeq = p->seq;
            if (++p->frame >= p->model->sequences[p->seq]->count) {
                p->frame = 0;
                p->flags |= 2;
            }
            p->time = (p->time - 1.f) / p->rate;
            previous = p->model->sequences[p->prevSeq];
            if (previous->format == 255)
                p->rate = *(float *)previous->frames[p->prevFrame];
            else {
                int ticks = *(short *)((unsigned)previous->frames[p->prevFrame] & 0xfffffff);
                if (ticks == 0)
                    p->rate = 0.f;
                else
                    p->rate = 1.f / ticks;
            }
            p->time *= p->rate;
        }
    }

    if (p->retarget)
        mobyAnimBuildRetargetedPoseBuffer_Metropolis(p, p->seq, p->frame, p->pose);
    else {
        seq = p->model->sequences[p->seq];
        if (seq->format == 255)
            p->pose = seq->frames[p->frame];
        else {
            mobyAnimDecodeFramePoseBuffer_Metropolis(seq->frames + seq->count + seq->format,
                    seq->frames[p->frame], p->pose, p->model->joints);
            func_1264E0(0);
        }
    }

    /* Without a previous sequence, blend against a temporary pose in scratchpad. */
    if (p->prevSeq == 255) {
        float time = p->time;
        float weight = delta / (1.f - (time - delta));
        void *out = p->output;
        void *prev = p->prevPose;

        p->time = 0.f;
        p->output = 0;
        p->prevPose = p->pose;
        mobyAnimBuildLayerScratchPose_Metropolis(p);
        p->time = time;
        p->prevPose = prev;
        p->output = out;
        mobyAnimBlendScratchPosePair_Metropolis(out, (void *)0x70000000, p->count, weight);
    } else {
        if (p->prevRetarget)
            mobyAnimBuildRetargetedPoseBuffer_Metropolis(p, p->prevSeq, p->prevFrame, p->prevPose);
        else {
            seq = p->model->sequences[p->prevSeq];
            if (seq->format == 255)
                p->prevPose = seq->frames[p->prevFrame];
            else {
                mobyAnimDecodeFramePoseBuffer_Metropolis(seq->frames + seq->count + seq->format,
                        seq->frames[p->prevFrame], p->prevPose, p->model->joints);
                func_1264E0(0);
            }
        }
        mobyAnimBuildLayerScratchPose_Metropolis(p);
    }
    p->status = 2;
}
