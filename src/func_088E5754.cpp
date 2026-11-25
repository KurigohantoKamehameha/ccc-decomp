/* 0x088E5754 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Releases the live resource with this id from D_08B68AD8. */
struct Ent { void* p0; int id; int f8; void* fC; };
extern "C" Ent D_08B68AD8[256];
extern "C" void func_088E56F0(int);
extern "C" void func_088E5754(int id){ int i; Ent* e; for (i = 0, e = D_08B68AD8; i < 256; i++, e++) { if (e->id == id && e->fC != 0) break; } if (i != 256) func_088E56F0(i); }
