/* 0x08816D48 — matches SNC 1.2.7503.0 -O2 CPP. */
struct B { char pad[0x44]; virtual ~B(); };
struct C : B { int f48; int f4C; struct E { int f50; int r[11]; } e[5]; };
extern "C" char D_08B64BB0[1], D_08B64980[1];
extern "C" C *D_08A282E0;
extern "C" void func_088FB21C(void *);
extern "C" void func_08817F70(void);
extern "C" void func_08816E0C(void);
extern "C" void func_0893B0C4(C *);
extern "C" void func_0881E170(void);
extern "C" void func_08807764(int);
extern "C" void func_08816D48(void){ if (D_08A282E0) { func_088FB21C(D_08B64BB0); func_088FB21C(D_08B64980); func_08817F70(); func_08816E0C(); func_0893B0C4(D_08A282E0); delete D_08A282E0; D_08A282E0 = 0; } func_0881E170(); func_08807764(0); }
