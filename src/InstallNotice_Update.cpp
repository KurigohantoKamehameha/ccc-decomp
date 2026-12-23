#include "game/pad.h"

struct O { char p[0x48]; int f48; };
extern "C" void Se_Play(int); extern "C" void InstallNotice_Close(O *);
inline bool Idle() { return g_Pad.btn[9].pressed == 0; }
extern "C" void InstallNotice_Update(O *o){ switch (o->f48) { case 0: break; case 1: o->f48 = 2; break; case 2: if (Idle()) { Se_Play(3); o->f48 = 3; } break; case 3: InstallNotice_Close(o); break; } }
