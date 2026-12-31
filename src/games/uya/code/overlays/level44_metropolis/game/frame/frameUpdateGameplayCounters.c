typedef struct {
    unsigned char pad[256];
    float axes[4];
    unsigned char reserved[144];
    int buttons;
} Input;

extern Input *D_002412E4;
extern int D_001D9718; /* idle frames */
extern int D_002412AC;
extern int D_00240508;
extern int D_00242B14;
extern int D_001D5BCC; /* mode index */
extern int D_002019F8[];
extern int D_00248698;
extern int D_002433A0;

void frameUpdateGameplayCounters_Metropolis(void)
{
    Input *input = D_002412E4;

    if (input->buttons || input->axes[2] != 0.0f || input->axes[3] != 0.0f ||
        input->axes[0] != 0.0f || input->axes[1] != 0.0f)
        D_001D9718 = 0;
    else
        D_001D9718++;

    D_002412AC++;
    D_00240508++;
    if (D_00242B14 && D_001D9718 < 900)
        D_002019F8[D_001D5BCC]++;
    if (D_00248698 != D_00240508 - 1)
        D_002433A0 = -1;
}
