/* shelf-compile-profile: shared */

extern char D_33FCB8[];

typedef struct Family5 {
    char pad[0x18];
    int index;
    int field_1C;
    int field_20;
    char pad2[0x44 - 0x24];
    int field_44;
} Family5;

typedef struct Family5Elem {
    char pad[72];
} Family5Elem;

void guberFamily5InitInstance_Metropolis(Family5 *self) {
    self->field_44 = -1;
    self->field_1C = 0;
    self->field_20 = 0;
    self->index = (Family5Elem *)self - (Family5Elem *)D_33FCB8;
}
