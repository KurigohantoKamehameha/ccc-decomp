/* 0x0897D930 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { int f0; };
extern "C" char D_08A24028[1];
extern "C" int strlen();
extern "C" int strncmp(int, void*, int);
extern "C" int func_0897D930(int p0, S1* p1){ int r0 = strlen(); if (((unsigned int)r0 < 13) == 0) { int r1 = strncmp(p0, (&D_08A24028), 9); if (r1 != 0) { p1->f0 = 0; return 0; } p1->f0 = 1; return 0; } p1->f0 = 0; return 0; }
