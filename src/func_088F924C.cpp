#include "game/vec.h"

struct Ring { Vec3W buf[32]; int idx; int pad[3]; int count; };
struct O { char pad[0x50]; Ring r; char pad2[0x270 - 0x50 - sizeof(Ring)]; Vec3W* f270; };
extern "C" int g_GameState;
extern "C" void func_088F8DE0(Ring*, const Vec3W*);
extern "C" void func_088F924C(O* o){ if (!g_GameState) func_088F8DE0(&o->r, o->f270); }
