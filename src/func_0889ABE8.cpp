/* 0x0889ABE8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x15C]; int f15C; };
extern "C" S1* D_08A28D70;
extern "C" char D_089B8EA8[];
extern "C" int func_089A2ED0(void*, void*);
extern "C" int func_089A2E10(void*, int);
extern "C" void func_0889ABE8(void){ if (!(D_08A28D70 == 0)) { int r0 = func_089A2ED0(((char*)D_08A28D70 + 332), (&D_089B8EA8)); if (!(r0 == 0)) { if (!(D_08A28D70->f15C != 0)) { func_089A2E10(((char*)D_08A28D70 + 332), 0x1); } } } return; }
