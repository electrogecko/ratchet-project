// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_text_bracket.h"

extern void *func_11D534(void *addr, int value, int count);
extern void *guiArenaAllocBlock_Metropolis(void *arena);
extern void *cppPlacementNewReturnBlock_Metropolis(int size, void *block);
extern void guiAnimImageBehaviorInit_Metropolis(void *obj, int word, void *arena);
extern void guiAnimBehaviorResolveResourceKey_Metropolis(void *obj, void *resource, int index);
extern void guiAnimBehaviorSetFrame_Metropolis(char *p, float val);
extern void guiBehaviorSetVisibleFloat_Metropolis(void *obj, int flag);
extern int guiBehaviorGetColorPtr_Metropolis(char *p);
extern char D_245550[], D_245560[];
extern char *D_00242BD0;

void guiTextBracketWidgetCtor_Metropolis(TextBracketWidget *w, void *arena)
{
    register float *v __asm__("$2");
    w->text[0] = 0;
    w->halfHeight = 0;
    w->halfWidth = 0;
    w->state = 0;
    w->flags = 0;
    w->width = 40;
    w->font = 1;
    w->lines = 1;
    func_11D534(w->starts, 0, 120);

    /* Without an arena retail expects existing visible and border cells. */
    if (arena) {
        v = cppPlacementNewReturnBlock_Metropolis(16, guiArenaAllocBlock_Metropolis(arena));
        v[0] = 255.0f;
        v[1] = 108.0f;
        v[2] = 0.0f;
        v[3] = 0.0f;
        w->position = v;

        v = cppPlacementNewReturnBlock_Metropolis(16, guiArenaAllocBlock_Metropolis(arena));
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = 0.0f;
        v[3] = 0.0f;
        *(int *)v = 0x600E5092;
        w->inside = (unsigned int *)v;

        v = cppPlacementNewReturnBlock_Metropolis(16, guiArenaAllocBlock_Metropolis(arena));
        w->visible = v;
        v[1] = 0.0f;
        v[2] = 0.0f;
        v[3] = 0.0f;
        v[0] = 0.0f;

        v = cppPlacementNewReturnBlock_Metropolis(16, guiArenaAllocBlock_Metropolis(arena));
        w->border = (unsigned int *)v;
        v[1] = 0.0f;
        v[2] = 0.0f;
        v[3] = 0.0f;
        v[0] = 0.0f;
    }

    guiAnimImageBehaviorInit_Metropolis(w->left, (int)D_245550, arena);
    guiAnimBehaviorResolveResourceKey_Metropolis(w->left, D_00242BD0 + 28816, 12);
    guiAnimBehaviorSetFrame_Metropolis(w->left, 0.02f);
    guiBehaviorSetVisibleFloat_Metropolis(w->left, 1);
    *(int *)guiBehaviorGetColorPtr_Metropolis(w->left) = 0x332299DE;

    guiAnimImageBehaviorInit_Metropolis(w->right, (int)D_245560, arena);
    guiAnimBehaviorResolveResourceKey_Metropolis(w->right, D_00242BD0 + 28816, 13);
    guiBehaviorSetVisibleFloat_Metropolis(w->right, 1);
    *(int *)guiBehaviorGetColorPtr_Metropolis(w->right) = 0x332299DE;
    *w->border = 0x8066CCFF;
    w->timer = 0;
    *w->visible = 0.0f;
}
