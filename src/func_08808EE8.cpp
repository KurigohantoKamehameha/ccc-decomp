/* 0x08808EE8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x5DC]; int f5DC; };
extern "C" int func_08810784(void*);
extern "C" int func_08808EE8(S1* p0){ int r0 = func_08810784(((char*)p0 + 1584)); p0->f5DC = 0; return r0; }
