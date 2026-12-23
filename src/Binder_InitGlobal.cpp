#include "game/binder.h"

extern "C" Binder g_Binder;
extern "C" void Binder_InitGlobal(void){ g_Binder.f0 = 0; g_Binder.f4 = 0; g_Binder.f8 = 0; g_Binder.fC = 0; g_Binder.f10 = 0; g_Binder.f14 = 0; g_Binder.switching = 0; g_Binder.f1C = 0; g_Binder.f20 = 0; g_Binder.errorKind = 0; g_Binder.f28 = 0; g_Binder.f29 = 1; }
