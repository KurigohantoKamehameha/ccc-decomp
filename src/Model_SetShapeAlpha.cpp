#include "game/model.h"

struct Bone { char pad[0xE0]; short id; char pad2[0xE]; };
struct Skel { int n; Bone* b; int n8; int pad[1]; int f10; };
struct E16 { int a, b, c; unsigned char bC; char pad[3]; };
struct E24 { int w[6]; };
struct E64 { int w[16]; };

extern "C" void Model_SetShapeAlpha(Model* o, int i, unsigned char v){ if (((Skel *)o->data) && ((E16 *)o->materials) && i >= 0 && i < ((Skel *)o->data)->f10) ((E16 *)o->materials)[i].bC = v; }
