extern "C" int func_08996A84(void);
extern "C" void func_088EE314(void);
extern "C" void func_088E7710(int, int);
extern "C" void func_088EE3DC(void);
extern "C" void sceGuSetAllStatus(int);
extern "C" int D_08A29774;
extern "C" void func_088EDE24(void);
extern "C" void func_088EE6C0(void){ int i; int s; func_088EDE24(); s = func_08996A84(); func_088EE314(); for (i = 0; i < D_08A29774; i++) func_088E7710(i, 0); func_088EE3DC(); sceGuSetAllStatus(s); }
