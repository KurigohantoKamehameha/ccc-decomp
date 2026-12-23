#include "game/model.h"

struct Bone { char pad[0xE0]; short id; char pad2[0xE]; };
struct Skel { int n; Bone* b; int n8; int pad[1]; int f10; };
extern "C" int Model_GetBoneId(Model* o, int i){ Skel* s = ((Skel *)o->data); if (!s) return -1; if (i < 0 || i >= s->n) return -1; return s->b[i].id; }
