/* 0x088C3CA0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x34]; unsigned char f34; };
extern "C" S1* D_08A29428;
extern "C" void func_088C3CA0(void){ if (!(D_08A29428 == 0)) { D_08A29428->f34 = 0x1; } D_08A29428 = 0; return; }
