#include "game/binder.h"

extern "C" Binder g_Binder;

extern "C" void Binder_InitGlobal(void)
{
    g_Binder.binder = 0;
    g_Binder.work = 0;
    g_Binder.workSize = 0;
    g_Binder.bindId = 0;
    g_Binder.f10 = 0;
    g_Binder.bindState = 0;
    g_Binder.switching = 0;
    g_Binder.switchState = 0;
    g_Binder.usesSaved = 0;
    g_Binder.errorKind = 0;
    g_Binder.errorShown = 0;
    g_Binder.usesNotice = 1;
}
