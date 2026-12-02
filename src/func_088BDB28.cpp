struct B { char pad[0x44]; virtual ~B(); };
struct C : B { int f48; };
extern "C" C *D_08A293E8;
extern "C" void LayoutRes_Unload(int);
extern "C" void func_088E59CC(int);
extern "C" void func_088BDB28(void){ if (D_08A293E8) { LayoutRes_Unload(0x31); func_088E59CC(D_08A293E8->f48); delete D_08A293E8; D_08A293E8 = 0; } }
