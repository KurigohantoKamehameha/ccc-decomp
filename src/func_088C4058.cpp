/* 0x088C4058 — matches SNC 1.2.7503.0 -O2 CPP. */
struct B { char pad[0x44]; virtual ~B(); };
struct C : B { int f48; };
extern "C" C *D_08A29430;
extern "C" void func_088F06EC(int);
extern "C" void func_088C4058(void){ if (D_08A29430) { func_088F06EC(0x100); delete D_08A29430; D_08A29430 = 0; } }
