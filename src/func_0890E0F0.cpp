/* 0x0890E0F0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Requests closing a file: loading entries (state 0x14) are marked 0x32, finished ones are closed now. */
struct F { int f0; int f4; int f8; int fC; int f10; int pad14[11]; unsigned int f40; unsigned int f44; int pad48[2]; void* f50; int f54; int f58; int f5C; int f60[2]; int f68; int f6C; };
extern "C" void func_0890DA58(F*);
extern "C" int func_0890E0F0(F* f){ if (f) { if (f->f44 != 0x32 && f->f44 != 0x33) { if (f->f44 == 0x14) f->f44 = 0x32; else func_0890DA58(f); return 1; } } return 0; }
