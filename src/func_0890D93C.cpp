/* 0x0890D93C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Constructor of a file entry (clears size, flags, buffers and links). */
struct F { int f0; int f4; int f8; int fC; int f10; int pad14[11]; unsigned int f40; int f44; int pad48[2]; void* f50; int f54; int f58; int f5C; int f60[2]; int f68; int f6C; };
extern "C" void func_0890E5AC(F*);
extern "C" F* func_0890D93C(F* f){ func_0890E5AC(f); f->f5C = 0; f->f8 = 0; f->fC = 0; f->f10 = 0; f->f58 = 0; f->f68 = 0; f->f6C = 0; return f; }
