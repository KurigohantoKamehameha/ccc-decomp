#include "game/model.h"
#include "game/tex_ref.h"
struct E { char p[0x20]; int f20; char q[0x30 - 0x24]; };
struct T { int a, b; int n; struct E *e; };


void TexRef_SetTexture(struct TexRef *);
void Model_ClearMaterialAnim(struct Model *o){ int i; if (((struct T *)o->data)) { for (i = 0; i < ((struct T *)o->data)->n; i++) { if (((struct T *)o->data)->e[i].f20) TexRef_SetTexture(&((struct TexRef *)o->textures)[i]); } } o->materialAnim = 0; }
