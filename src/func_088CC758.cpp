/* 0x088CC758 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x34]; unsigned char f34; char pad35[0x13]; int f48; };
extern "C" S1* D_08A29550;
extern "C" int func_088E59CC(int);
extern "C" void func_088CC758(void){ if (D_08A29550 == 0) { return; } func_088E59CC(D_08A29550->f48); D_08A29550->f34 = 0x1; D_08A29550 = 0; return; }
