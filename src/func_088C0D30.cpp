/* 0x088C0D30 — matches SNC 1.2.7503.0 -O2 CPP. */
struct B { char pad[0x44]; virtual ~B(); };
struct C : B { int f48; int f4C; struct E { int pad[2]; int f50; int r[9]; } e[5]; };
extern "C" char D_08B64BB0[1], D_08B64980[1];
extern "C" C *D_08A29408;
extern "C" void func_088E46E4(int);
extern "C" void func_088F06EC(int);
extern "C" void func_088E5754(int);
extern "C" void func_088E59CC(int);
extern "C" void func_088C0D30(void){ if (D_08A29408) { func_088E46E4(0x29); func_088E46E4(0x2A); func_088F06EC(0x19); func_088F06EC(0x1C); func_088F06EC(0x116); func_088E5754(0x14); func_088E59CC(D_08A29408->f48); func_088E59CC(D_08A29408->f4C); delete D_08A29408; D_08A29408 = 0;  } }
