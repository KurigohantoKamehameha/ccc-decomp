/* 0x08976C6C — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S1 { char pad0[0x4]; int f4; };
extern "C" char D_08A22B30[1];
extern "C" char D_08A22B3C[1];
extern "C" int func_08984A78();
extern "C" int strlen(int, void*, int);
extern "C" int func_08984910(int, void*, int);
extern "C" int func_08976C6C(S1* p0){ if (p0 == 0) { func_08984A78(); return -1; } int r1 = strlen(p0->f4, (&D_08A22B30), -2); if (((unsigned int)r1 < 32) == 0) { func_08984910(0, (&D_08A22B3C), 31); return -1; } return 420; }
