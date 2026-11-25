/* 0x088C5A18 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x48]; int f48; };
extern "C" int D_08A29AA0;
extern "C" char D_089BC310[];
extern "C" int func_08912538(int);
extern "C" int func_088E46E4(int);
extern "C" int func_088F06EC(int);
extern "C" int func_088E5754(int);
extern "C" int func_08911DD8(int, int);
extern "C" int func_088E59CC(int);
extern "C" int func_0890D4E0(void*);
extern "C" int func_088C5A18(S1* p0){ func_08912538(D_08A29AA0); func_088E46E4(0x48); func_088F06EC(0x107); func_088E5754(0x20); func_08911DD8(D_08A29AA0, 0xD4); if (!(p0->f48 == 0)) { func_088E59CC(p0->f48); } int r6 = func_0890D4E0((&D_089BC310)); return r6; }
