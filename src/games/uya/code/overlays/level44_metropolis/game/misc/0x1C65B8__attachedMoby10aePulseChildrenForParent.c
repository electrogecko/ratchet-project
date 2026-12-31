// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) Vec4;
struct Pvar { char pad0[0x160]; void *parent; };
struct Moby { char pad0[0x68]; struct Pvar *pvar; };
extern struct Moby *D_002498A8[2];
extern void mobyColorPulseQueuePushDefault_Metropolis(struct Moby *, void *, int, Vec4 *, float);

void attachedMoby10aePulseChildrenForParent_Metropolis(void *parent)
{
    if (parent != 0)
    {
        int i;
        for (i = 0; i < 16; i++)
        {
            struct Moby *m = D_002498A8[i];
            if (m != 0 && m->pvar->parent == parent)
            {
                Vec4 col = { 0.0f, 0.0f, 0.0f, 0.0f };
                col.x = 1.0f;
                col.y = 1.0f;
                col.z = 1.0f;
                col.w = 1.0f;
                mobyColorPulseQueuePushDefault_Metropolis(m, parent, 0x10000, &col, 5.0f);
                return;
            }
        }
    }
}
