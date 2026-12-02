extern "C" int g_Sound;
extern "C" int func_0884B8FC();
extern "C" int Sound_FreeBank(int, int, int);
extern "C" int func_0884BA10(void){ int ret = 0x0; int r0 = func_0884B8FC(); if (!(r0 == -1)) { Sound_FreeBank(g_Sound, r0, g_Sound); ret = 0x1; } return ret; }
