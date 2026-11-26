/* 0x08985248 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
extern "C" char D_08A25540[1];
extern "C" int memcmp(int, void*, int);
extern "C" int func_08985248(int p0, int p1){ if (((p1 + 0) < 8) == 0) { int r0 = memcmp(p0, (&D_08A25540), 8); return (((unsigned int)r0 < 1) + 0); } return ((0 + 0) + 0); }
