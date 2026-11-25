/* 0x088C5404 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x48]; int f48; };
extern "C" char D_089BC238[];
extern "C" int func_088E46E4(int);
extern "C" int func_088F06EC(int);
extern "C" int func_088E5754(int);
extern "C" int func_088E59CC(int);
extern "C" int func_0890D4E0(void*);
extern "C" int func_088C5404(S1* p0){ func_088E46E4(0x47); func_088F06EC(0x108); func_088E5754(0x1F); if (!(p0->f48 == 0)) { func_088E59CC(p0->f48); } int r4 = func_0890D4E0((&D_089BC238)); return r4; }
