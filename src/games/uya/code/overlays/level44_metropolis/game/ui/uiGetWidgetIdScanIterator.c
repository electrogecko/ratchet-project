// shelf-compile-profile: g32_opt_stack_ps2eeas_g32
// shelf-hoist-only: D_001DA4E0 D_001DDA88 D_001DDA9C D_001DDAA0 D_001DDAB4 D_001DDAB8 D_001DDACC D_001DDAD0 D_001DDAE4 D_001DDAE8 D_001DDAFC

extern int uiActivateDeferredWidgetById_Metropolis(int, unsigned int);
extern void *uiInitWidgetIdScanIterator_Metropolis(char *, int, int, int, int);
extern void *D_001DA4E0[5];
extern int D_001DDA88[5], D_001DDA9C;
extern int D_001DDAA0[5], D_001DDAB4;
extern int D_001DDAB8[5], D_001DDACC;
extern int D_001DDAD0[5], D_001DDAE4;
extern int D_001DDAE8[5], D_001DDAFC;

void *uiGetWidgetIdScanIterator_Metropolis(int index)
{
    if (!D_001DDA9C) {
        uiInitWidgetIdScanIterator_Metropolis((char *)D_001DDA88, 0, 1023, 0,
                                             (int)uiActivateDeferredWidgetById_Metropolis);
        D_001DDA9C = 1;
    }
    if (!D_001DDAB4) {
        uiInitWidgetIdScanIterator_Metropolis((char *)D_001DDAA0, 0, 1023, 1,
                                             (int)uiActivateDeferredWidgetById_Metropolis);
        D_001DDAB4 = 1;
    }
    if (!D_001DDACC) {
        uiInitWidgetIdScanIterator_Metropolis((char *)D_001DDAB8, 0, 1023, 2,
                                             (int)uiActivateDeferredWidgetById_Metropolis);
        D_001DDACC = 1;
    }
    if (!D_001DDAE4) {
        uiInitWidgetIdScanIterator_Metropolis((char *)D_001DDAD0, 0, 1023, 3,
                                             (int)uiActivateDeferredWidgetById_Metropolis);
        D_001DDAE4 = 1;
    }
    if (!D_001DDAFC) {
        uiInitWidgetIdScanIterator_Metropolis((char *)D_001DDAE8, 0, 1023, 3,
                                             (int)uiActivateDeferredWidgetById_Metropolis);
        D_001DDAFC = 1;
    }

    return D_001DA4E0[index];
}
