/* 0x0897F768 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
extern "C" char D_08A24564[1];
extern "C" int func_08984348(void*, int);
extern "C" int func_08984A78(int, void*, int);
extern "C" int func_0897F8F4(int, int, int);
extern "C" int func_0897F768(int p0, int p1){ int r0 = func_08984348(((char*)p0 + 160), 1); if (r0 == 1) { func_08984A78(0, (&D_08A24564), -4); return -4; } int r2 = func_0897F8F4(p0, p1, 0); func_08984348(((char*)p0 + 160), 0); return r2; }
