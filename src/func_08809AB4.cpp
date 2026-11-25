/* 0x08809AB4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x210]; float f210; float f214; float f218; char pad21C[0x804]; float fA20; float fA24; float fA28; };
extern "C" void* func_08809AB4(S1* p0){ p0->fA20 = p0->f210; p0->fA24 = p0->f214; p0->fA28 = p0->f218; return (void*)((char*)p0 + 2592); }
