/* 0x088C88D8 — matches SNC 1.2.7503.0 -O2 CPP. */
struct B { char pad[0x44]; virtual ~B(); };
struct C : B { int f48; };
extern "C" C *D_08A294B0;
extern "C" void func_088A2AB4(void);
extern "C" void func_088E46E4(int);
extern "C" void func_088F06EC(int);
extern "C" void func_088E5754(int);
extern "C" void func_088E59CC(int);
extern "C" void func_088C88D8(void){ if (D_08A294B0) { func_088A2AB4(); func_088E46E4(0x36); func_088F06EC(0x11B); func_088E5754(0x17); func_088E59CC(D_08A294B0->f48); delete D_08A294B0; D_08A294B0 = 0; } }
