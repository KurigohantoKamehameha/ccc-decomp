extern "C" int sceUtilityUnloadModule(int);
extern "C" int func_08915CBC(void){ int r0 = sceUtilityUnloadModule(0x303); if (r0 >= 0) { return 0; } return -1; }
