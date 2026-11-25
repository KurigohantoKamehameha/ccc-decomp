/* 0x088E5800 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Pointer to 8-byte entry k of the live resource with this id, or null. */
struct Ent { void* p0; int id; int f8; void* fC; };
extern "C" Ent D_08B68AD8[256];
extern "C" double* func_088E5800(int id, int k){ int i; Ent* e; for (i = 0, e = D_08B68AD8; i < 256; i++, e++) { if (e->id == id && e->fC != 0) break; } if (i == 256) return 0; return (double*)e->fC + k; }
