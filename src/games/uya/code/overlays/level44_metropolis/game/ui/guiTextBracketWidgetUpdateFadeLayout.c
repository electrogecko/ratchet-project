// shelf-compile-profile: g8_opt_stack_fpu2_divsub_ps2eeas_g8
// shelf-hoist-only: D_001D9D84 D_001D9D88

#include "metropolis_text_bracket.h"

extern float D_001D9D84, D_001D9D88;
extern void guiAnimBehaviorSetFrame_Metropolis(char *p, float val);
extern int guiBehaviorGetColorPtr_Metropolis(char *p);

void guiTextBracketWidgetUpdateFadeLayout_Metropolis(TextBracketWidget *w)
{
    int alpha = ((unsigned char *)w->inside)[3];
    register unsigned int *color __asm__("$2");
    register float minHeight __asm__("$f22");
    register float baseHeight __asm__("$f23");
    float fraction;
    register float scaleX __asm__("$f12");
    register float ratio __asm__("$f0");
    register float threshold __asm__("$f21");
    register float zero __asm__("$f20");

    if (w->timer > 0) {
        alpha += 8;
        if (alpha > 128) alpha = 128;
        w->timer--;
    } else {
        alpha -= 8;
        if (alpha < 0) alpha = 0;
    }
    if (alpha == 0) {
        *w->visible = 0.0f;
        return;
    }

    minHeight = 14.0f;
    baseHeight = 23.5f;
    zero = 0.0f;
    *w->inside = (*w->inside & 0xffffff) | ((unsigned int)alpha << 24);
    *w->border = (*w->border & 0xffffff) | ((unsigned int)alpha << 24);
    color = (unsigned int *)guiBehaviorGetColorPtr_Metropolis(w->left);
    *color = (*color & 0xffffff) | ((unsigned int)alpha << 24);
    color = (unsigned int *)guiBehaviorGetColorPtr_Metropolis(w->right);
    *color = (*color & 0xffffff) | ((unsigned int)alpha << 24);

    /* Only fonts 0 and 1 recalculate the bracket geometry. */
    switch (w->font) {
    case 0: goto layout;
    case 1:
    layout:
        scaleX = 0.5675f;
        threshold = zero;
        w->xPad = 8;
        w->yPad = 6;
        w->halfWidth = (w->width >> 1) + 8;
        w->halfHeight = ((w->lines * 16) >> 1) + 6;
        ratio = ((float)w->halfWidth - 40.0f) / 202.0f;
        scaleX = ratio * scaleX;
        guiAnimBehaviorSetFrame_Metropolis(w->right, scaleX + 0.005f);
        /* Zero overrides only the left animation. */
        if (D_001D9D84 > threshold)
            guiAnimBehaviorSetFrame_Metropolis(w->right, D_001D9D84);
        fraction = ((float)w->halfHeight - minHeight) / 152.0f;
        guiAnimBehaviorSetFrame_Metropolis(w->left, fraction * 0.85f + 0.03f);
        if (D_001D9D88 >= threshold)
            guiAnimBehaviorSetFrame_Metropolis(w->left, D_001D9D88);
        w->extent = fraction * 306.0f + baseHeight;
        break;
    case 2:
        break;
    }
}
