#include "game/mob_layout.h"

struct S2;

struct S2 { int f0; };
extern "C" int RenderTask_GetMobId(MobLayout* p0){  return ((S2 *)p0->f1C)->f0; }
