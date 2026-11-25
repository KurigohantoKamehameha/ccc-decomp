/* 0x08915CBC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int sceUtilityUnloadModule(int);
extern "C" int func_08915CBC(void){ int r0 = sceUtilityUnloadModule(0x303); if (r0 >= 0) { return 0; } return -1; }
