/* shelf-compile-profile: shared */

extern int uiWidgetIsBaseTypeOrDefault_Metropolis(void *, int);

int uiAnimWidgetIsBaseType_Metropolis(void *widget, int type)
{
    if (type != 3)
    {
        return uiWidgetIsBaseTypeOrDefault_Metropolis(widget, type);
    }
    return 1;
}
