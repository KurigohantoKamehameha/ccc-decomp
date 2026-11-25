/* 0x0888DE80 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (fields named by offset). */
struct S1;
struct S1 { char pad0[0x48]; int f48; };
extern "C" int func_08805648(void*);
extern "C" int func_0888CE4C(void*);
extern "C" int func_088E46E4(int);
extern "C" int func_088F06EC(int);
extern "C" int func_088E5754(int);
extern "C" int func_088E59CC(int);
extern "C" void func_0888DE80(S1* p0){ func_08805648(((char*)p0 + 176)); func_0888CE4C(((char*)p0 + 80)); func_088E46E4(0x4B); func_088F06EC(0x105); func_088E5754(0x22); if (!(p0->f48 == 0)) { func_088E59CC(p0->f48); } return; }
