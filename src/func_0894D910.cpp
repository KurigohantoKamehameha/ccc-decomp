/* 0x0894D910 — matches SNC 1.2.7503.0 -O2 CPP. */
extern "C" int D_08A29758;
extern "C" char *sceGeEdramGetAddr(void);
extern "C" char *func_0894D910(void){ char *p = sceGeEdramGetAddr(); if (!(D_08A29758 & 1)) p += 0x44000; return p; }
