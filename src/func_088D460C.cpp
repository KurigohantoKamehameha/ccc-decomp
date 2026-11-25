/* 0x088D460C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x34]; unsigned char f34; };
extern "C" S1* D_08A29620;
extern "C" void func_088D460C(void){ if (!(D_08A29620 == 0)) { D_08A29620->f34 = 0x1; } D_08A29620 = 0; return; }
