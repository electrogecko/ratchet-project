/* shelf-compile-profile: shared */

extern int uiWidgetIsBaseTypeOrDefault_Metropolis(void *, int);

int uiTextWidgetIsType_Metropolis(void *widget, int type)
{
    if (type != 2)
    {
        return uiWidgetIsBaseTypeOrDefault_Metropolis(widget, type);
    }
    return 1;
}
