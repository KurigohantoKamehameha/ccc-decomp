#include "game/mob.h"

struct S34 { int x; char pad[0x30]; };
struct S28 { int x; char pad[0x24]; };
struct P2 { int a; char* b; };
struct H { short flags; short pad; int trackCount; int length; P2* tracks; };

extern "C" int Mob_GetTrackLength(Mob* o, H* h, int k){ int fl = h->flags & 2; P2* p = &h->tracks[k]; char* b = p->b; int a = p->a; if (fl) return ((S34*)b)[a - 1].x + o->extraFrames; return ((S28*)b)[a - 1].x + o->extraFrames; }
