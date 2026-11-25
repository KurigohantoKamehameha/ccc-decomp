/* 0x0890FFD4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Unloads the network utility modules. */
extern "C" int sceUtilityUnloadModule(int);
extern "C" int func_0890FFD4(void){ int r = sceUtilityUnloadModule(0x302); if (r < 0) return r; r = sceUtilityUnloadModule(0x300); if (r < 0) return r; return sceUtilityUnloadModule(0x301); }
