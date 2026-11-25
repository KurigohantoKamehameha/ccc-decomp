/* 0x08914BE4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x5A0]; int f5A0; };
extern "C" int sceUtilityGamedataInstallInitStart();
extern "C" int func_08914BE4(S1* p0){ int r0 = sceUtilityGamedataInstallInitStart(); if (r0 != 0) { return 0; } p0->f5A0 = 0; return 0x1; }
