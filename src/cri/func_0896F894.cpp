/* 0x0896F894 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct S1;
struct S2;
struct S1 { char pad0[0x4]; S2* f4; };
struct S2 { char pad0[0x4]; int f4; char pad8[0x10]; int f18; };
extern "C" S1* D_08AF0D30;
extern "C" int func_0896F894(void){ int lv0 = 0; S2* lv1 = D_08AF0D30->f4; while (lv1 != 0) { lv0 = (lv0 + ((unsigned int)lv1->f18 < 1)); lv1 = (S2*)lv1->f4; } return lv0; }
