extern "C" int g_Sound;
extern "C" int func_0884B8FC();
extern "C" int Sound_LoadBank(int, int, int);
extern "C" int func_0884B9C4(void){ int ret = 0x0; int r0 = func_0884B8FC(); if (!(r0 == -1)) { Sound_LoadBank(g_Sound, r0, g_Sound); ret = 0x1; } return ret; }
