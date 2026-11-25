/* 0x088EE63C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Runs func_088E7710(i, 1) for every layer between a begin/end pair, saving and restoring a GU state. */
extern "C" int func_08996A84(void);
extern "C" void func_088EE314(void);
extern "C" void func_088E7710(int, int);
extern "C" void func_088EE3DC(void);
extern "C" void func_089963E4(int);
extern "C" int D_08A29774;
extern "C" void func_088EE63C(void){ int i; int s = func_08996A84(); func_088EE314(); for (i = 0; i < D_08A29774; i++) func_088E7710(i, 1); func_088EE3DC(); func_089963E4(s); }
