struct Pad { char p[0x54]; int f54; };
extern "C" Pad g_Pad;
struct O { char p[0x48]; int f48; };
extern "C" void Se_Play(int); extern "C" void func_088E1318(O *);
inline bool Idle() { return g_Pad.f54 == 0; }
extern "C" void func_088E11C8(O *o){ switch (o->f48) { case 0: break; case 1: o->f48 = 2; break; case 2: if (Idle()) { Se_Play(3); o->f48 = 3; } break; case 3: func_088E1318(o); break; } }
