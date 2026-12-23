#include "game/model.h"

struct Bone { char pad[0xE0]; short id; char pad2[0xE]; };
struct Skel { int n; Bone* b; int n8; int pad[1]; int f10; };
extern "C" int Model_GetTextureCount(Model* o){ int r = 0; if (((Skel *)o->data)) r = ((Skel *)o->data)->n8; return r; }
