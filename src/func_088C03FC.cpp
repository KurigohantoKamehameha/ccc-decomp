/* 0x088C03FC — matches SNC 1.2.7503.0 -O2 CPP. */
struct B { char pad[0x44]; virtual ~B(); };
struct C : B { int f48; int f4C; struct E { int f50; int r[11]; } e[5]; };
extern "C" char D_08B64BB0[1], D_08B64980[1];
extern "C" C *D_08A29400;
extern "C" void func_088E46E4(int);
extern "C" void func_088E59CC(int);
extern "C" void func_088F06EC(int);
extern "C" void func_088C03FC(void){ if (D_08A29400) { func_088E46E4(0x3F); for (int i = 0; i < 5; i++) func_088E59CC(D_08A29400->e[i].f50); func_088F06EC(0x3F); delete D_08A29400; D_08A29400 = 0;  } }
