/* 0x08818138 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_08B5D330[];
extern "C" char func_08808978[];
extern "C" int func_08988760(void*, int, int, void*, int, int);
extern "C" int func_08818138(void){ int r0 = func_08988760((&D_08B5D330), 0x4, 0x1C10, (&func_08808978), 0, 0); return r0; }
