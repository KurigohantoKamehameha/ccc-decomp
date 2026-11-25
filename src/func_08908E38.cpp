/* 0x08908E38 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Copies a type-2 table (0x200 bytes) out of a block. */
struct H { unsigned short h0, h2; int a, b; void* fC; };
extern "C" int func_08908C34(H*);
extern "C" void* memcpy(void*, const void*, unsigned int);
extern "C" int func_08908E38(H* h, void* dst){ if (!dst) return 0; if (func_08908C34(h) != 2) return 0; memcpy(dst, h->fC, 0x200); return 1; }
