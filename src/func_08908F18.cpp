/* 0x08908F18 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Copies a type-1 table into dst (arguments swapped), 0 on type mismatch. */
struct H { unsigned short h0, h2; int a, b; void* fC; };
extern "C" int func_08908C34(H*);
extern "C" void* memcpy(void*, const void*, unsigned int);
extern "C" int func_08908DC8(H*, void*);
extern "C" int func_08908F18(void* x, H* h){ if (!h) return 0; if (func_08908C34(h) != 1) return 0; return func_08908DC8(h, x); }
