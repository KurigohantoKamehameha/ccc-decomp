struct G { int f0; int f4; int f8; int fC; int f10; int f14; int f18; int f1C; unsigned char b20; char p[3]; int f24; unsigned char b28; unsigned char b29; };
extern "C" G g_Binder;
extern "C" void Binder_InitGlobal(void){ g_Binder.f0 = 0; g_Binder.f4 = 0; g_Binder.f8 = 0; g_Binder.fC = 0; g_Binder.f10 = 0; g_Binder.f14 = 0; g_Binder.f18 = 0; g_Binder.f1C = 0; g_Binder.b20 = 0; g_Binder.f24 = 0; g_Binder.b28 = 0; g_Binder.b29 = 1; }
