/* 0x0893CB94 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
extern "C" char D_08B6C758[];
extern "C" int memcpy(void*, int, int);
extern "C" int func_0893CB94(int p0){ int r0 = memcpy((&D_08B6C758), p0, 0x38); return r0; }
