/* 0x088E5434 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Address of record s inside a loaded resource: sums the counts of the first n blocks, records are 0x34 or 0x28 bytes (flag 2). */
struct P { int a; char* b; };
struct H { short flags; short pad; int n4; int f8; P* fC; };
extern "C" char* func_088E5434(H* h, int n){ int s = 0; int i; char* b; for (i = 0; i < n; i++) s += h->fC[i].a; b = (char*)(h->n4 * 8 + (int)h) + 0x10; if (h->flags & 2) return b + s * 0x34; return b + s * 0x28; }
