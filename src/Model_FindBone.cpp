#include "game/model.h"

struct Bone { char pad[0xE0]; short id; char pad2[0xE]; };
struct Skel { int n; Bone* b; int n8; int pad[1]; int f10; };
struct E16 { int a, b, c; unsigned char bC; char pad[3]; };
struct E24 { int w[6]; };
struct E64 { int w[16]; };

extern "C" int Model_FindBone(Model* o, int id){ if (id >= 0) { Skel* s = ((Skel *)o->data); if (s) { Bone* b = s->b; int n = s->n; int i; for (i = 0; i < n; i++, b++) { if (b->id == id) return i; } } return -1; } return -1; }
