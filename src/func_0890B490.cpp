/* 0x0890B490 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * True when the UMD is present and ready (drive stat 0x20 set, 0x05 clear). */
extern "C" int sceUmdGetDriveStat(void);
extern "C" int func_0890B490(void){ int st = sceUmdGetDriveStat(); if ((st & 0x20) && !(st & 5)) return 1; return 0; }
