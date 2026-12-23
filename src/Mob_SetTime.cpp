#include "game/mob.h"

struct B { int a, b, f8; };
struct A { int a; B* f4; };

static inline int Min(int a, int b){ if (a < b) return a; return b; }
extern "C" void Mob_SetTime(Mob* o, int v){ if (v == -1) { if (((A *)o->anim)) o->time = (((A *)o->anim)->f4->f8 + o->extraFrames) << 8; } else { o->time = v << 8; o->time = Min((((A *)o->anim)->f4->f8 + o->extraFrames) << 8, o->time); } }
