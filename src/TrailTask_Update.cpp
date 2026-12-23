#include "game/vec.h"
#include "game/trail_strip.h"
struct O { char pad[0x50]; TrailStrip r; char pad2[0x270 - 0x50 - sizeof(TrailStrip)]; Vec3W* f270; };
extern "C" int g_GameState;
extern "C" void TrailStrip_AddPoint(TrailStrip*, const Vec3W*);
extern "C" void TrailTask_Update(O* o){ if (!g_GameState) TrailStrip_AddPoint(&o->r, o->f270); }
