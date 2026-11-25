/* 0x0893ADE4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x8]; int f8; };
extern "C" int func_0890E5AC();
extern "C" void* func_0893ADE4(S1* p0){ func_0890E5AC(); p0->f8 = 0; return p0; }
