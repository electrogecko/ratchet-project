// shelf-compile-profile: g32_opt_stack_ps2eeas_g32
// shelf-hoist-only: D_1DDB00

typedef struct Item Item;
typedef void (*Callback)(Item *, int);

struct Item {
    Callback *methods;
    char data[24];
};

extern char D_1DDB00;
extern Item D_002493C8;

void func_004D42E0(void)
{
    Item *first = (Item *)&D_1DDB00;
    Item *p;

    if (first) {
        p = &D_002493C8;
        while (p != first) {
            --p;
            p->methods[4](p, 0);
        }
    }
}
