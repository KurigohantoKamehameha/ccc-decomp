extern "C" int sceUmdGetDriveStat(void);
extern "C" int func_0890B490(void){ int st = sceUmdGetDriveStat(); if ((st & 0x20) && !(st & 5)) return 1; return 0; }
