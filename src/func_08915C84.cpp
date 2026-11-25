/* 0x08915C84 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" int sceUtilityLoadModule(int);
extern "C" int func_08915C84(void){ int r0 = sceUtilityLoadModule(0x303); if (r0 >= 0) { return 0; } return -1; }
