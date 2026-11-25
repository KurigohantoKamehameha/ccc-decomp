/* 0x0887170C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x48]; int f48; };
extern "C" int func_088E46E4(int);
extern "C" int func_088F06EC(int);
extern "C" int func_088E5754(int);
extern "C" int func_088E59CC(int);
extern "C" void func_0887170C(S1* p0){ func_088E46E4(0x46); func_088F06EC(0x10A); func_088E5754(0x1E); if (p0->f48 == 0) { return; } func_088E59CC(p0->f48); return; }
