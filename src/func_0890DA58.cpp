/* 0x0890DA58 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Closes a file entry: frees its buffer unless borrowed (flag 0x10), unlinks it and returns it to the pool. */
struct F { int f0; int f4; int f8; int fC; int f10; int pad14[11]; unsigned int f40; int f44; int pad48[2]; void* f50; int f54; int f58; int f5C; int f60[2]; int f68; int f6C; };
extern "C" void* D_08B6C46C;
extern "C" void* func_088E1918(int);
extern "C" void func_0890E7CC(void*, void*);
extern "C" void func_088E41D0(void*);
extern "C" void func_088E416C(void*, F*);
extern "C" void func_0890DA58(F* f){ if (f) { if (!(f->f40 & 0x10) && f->f50) func_0890E7CC(func_088E1918(f->f54), f->f50); f->f50 = 0; func_088E41D0(f->f60); func_088E416C(D_08B6C46C, f); } }
