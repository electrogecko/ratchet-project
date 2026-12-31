// shelf-compile-profile: g8_opt_stack_fpu1_keeppairs_ps2eeas_g8

#include "metropolis_widget_rect.h"

void uiWidgetComputeAlignedRect_Metropolis(Widget *widget, Rect *parent, Rect *out, int align)
{
    computeWidgetRectInternal(widget, parent, out, align, 1);
}
