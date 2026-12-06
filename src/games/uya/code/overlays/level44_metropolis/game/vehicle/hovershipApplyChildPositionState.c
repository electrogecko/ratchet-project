/* shelf-compile-profile: shared */

typedef unsigned int u128 __attribute__((mode(TI)));

struct HovershipChild {
    unsigned char pad0[872];
    float f368;
    unsigned char pad1[80];
    int f3bc;
    unsigned char pad2[96];
    u128 f420;
};

struct HovershipParent {
    u128 pad0;
    u128 f10;
    unsigned char pad1[72];
    struct HovershipChild *child;
};

void hovershipApplyChildPositionState_Metropolis(struct HovershipParent *parent)
{
    struct HovershipChild *child = parent->child;

    if (child->f3bc != 0)
    {
        *(float *)((unsigned char *)parent + 24) = child->f368;
    }
    else
    {
        parent->f10 = child->f420;
    }
}
