/* 0x0895B99C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_08B6CB00[];
extern "C" char func_089A5AE8[];
extern "C" int func_08988594(void*, int, int, void*);
extern "C" int func_0895B99C(void){ int r0 = func_08988594((&D_08B6CB00), 0x24, 0x10, (&func_089A5AE8)); return r0; }
