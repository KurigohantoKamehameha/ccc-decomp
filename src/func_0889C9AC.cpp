/* 0x0889C9AC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x80]; unsigned char f80; };
extern "C" int func_0889C924(S1*);
extern "C" void* func_0889C9AC(S1* p0){ func_0889C924(p0); func_0889C924((S1*)((char*)p0 + 64)); p0->f80 = 0; return p0; }
