#include "game/vec.h"

struct Ring { Vec3W buf[32]; int idx; int pad[3]; int count; };
struct O { char pad[0x50]; Ring r; char pad2[0x270 - 0x50 - sizeof(Ring)]; Vec3W* f270; };
extern "C" int g_GameState;
extern "C" void TrailStrip_AddPoint(Ring*, const Vec3W*);
extern "C" void TrailTask_Update(O* o){ if (!g_GameState) TrailStrip_AddPoint(&o->r, o->f270); }
