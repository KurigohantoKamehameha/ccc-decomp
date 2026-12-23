extern "C" int func_08996A84(void);
extern "C" void GfxCmd_BeginState(void);
extern "C" void GfxCmd_RunLayer(int, int);
extern "C" void func_088EE3DC(void);
extern "C" void sceGuSetAllStatus(int);
extern "C" int D_08A29774;
extern "C" void PrimFilter_Capture(void);
extern "C" void GfxCmd_FlushFront(void){ int i; int s; PrimFilter_Capture(); s = func_08996A84(); GfxCmd_BeginState(); for (i = 0; i < D_08A29774; i++) GfxCmd_RunLayer(i, 0); func_088EE3DC(); sceGuSetAllStatus(s); }
