#include "game/model.h"
#include "game/tex_ref.h"
struct Bone { char pad[0xE0]; short id; char pad2[0xE]; };
struct Skel { int n; Bone* b; int n8; int pad[1]; int f10; };
struct E16 { int a, b, c; unsigned char bC; char pad[3]; };

struct E64 { int w[16]; };

extern "C" int TexRef_GetTexture(TexRef*);
extern "C" int Model_GetTextureAt(Model* o, int i){ int r = 0; if (((Skel *)o->data) && i >= 0 && i < ((Skel *)o->data)->n8) r = TexRef_GetTexture(&((TexRef *)o->textures)[i]); return r; }
