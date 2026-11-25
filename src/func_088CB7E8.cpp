/* 0x088CB7E8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x34]; unsigned char f34; char pad35[0x17]; int f4C; };
extern "C" S1* D_08A29524;
extern "C" int func_088E59CC(int);
extern "C" int func_0888CE4C(void*);
extern "C" void func_088CB7E8(void){ if (!(D_08A29524 == 0)) { func_088E59CC(D_08A29524->f4C); func_0888CE4C(((char*)D_08A29524 + 80)); D_08A29524->f34 = 0x1; D_08A29524 = 0; } return; }
