/* shelf-compile-profile: shared */

typedef unsigned int u128 __attribute__((mode(TI)));

struct LinkedStateObject {
    u128 q;
    int a;
    int b;
    int pad;
    float f;
    int c;
};

void effectSpawnLinkedStateObject_Metropolis(struct LinkedStateObject *obj, int a, int b, u128 *q, float f)
{
    obj->a = a;
    obj->b = b;
    obj->f = f;
    obj->c = 1;
    obj->q = *q;
}
