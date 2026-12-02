/* 0x0887ACB0 — matches SNC 1.2.7503.0 -O2 CPP. */
struct B { char pad[0x44]; virtual ~B(); };
struct C : B { int f48; int f4C; struct E { int pad[2]; int f50; int r[9]; } e[5]; };
extern "C" char D_08B64BB0[1], D_08B64980[1];
extern "C" C *D_08A289A8;
extern "C" void func_088E46E4(int);
extern "C" void func_088F06EC(int);
extern "C" void func_088E5754(int);
extern "C" void func_088E59CC(int);
extern "C" void func_088076D8(int);
extern "C" void func_088076F4(int);
extern "C" void func_08807710(int);
extern "C" void func_0887ACB0(void){ if (D_08A289A8) { func_088E46E4(0x3D); func_088E46E4(0x3E); func_088F06EC(0x114); func_088E5754(0x1A); func_088E59CC(D_08A289A8->f48); func_088E59CC(D_08A289A8->f4C); delete D_08A289A8; D_08A289A8 = 0; func_088076D8(-1); func_088076F4(-1); func_08807710(-1); } }
