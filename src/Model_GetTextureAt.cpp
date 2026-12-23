#include "game/model.h"
#include "game/tex_ref.h"
struct Bone { char pad[0xE0]; short id; char pad2[0xE]; };
struct Skel { int n; Bone* b; int n8; int pad[1]; int f10; };
extern "C" int TexRef_GetTexture(TexRef*);
extern "C" int Model_GetTextureAt(Model* o, int i){ int r = 0; if (((Skel *)o->data) && i >= 0 && i < ((Skel *)o->data)->n8) r = TexRef_GetTexture(&((TexRef *)o->textures)[i]); return r; }
