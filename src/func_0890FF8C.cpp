/* 0x0890FF8C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Loads the network utility modules 0x300-0x302. */
extern "C" int sceUtilityLoadModule(int);
extern "C" int func_0890FF8C(void){ int r = sceUtilityLoadModule(0x300); if (r < 0) return r; r = sceUtilityLoadModule(0x301); if (r < 0) return r; return sceUtilityLoadModule(0x302); }
