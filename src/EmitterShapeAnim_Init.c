#include "game/vec.h"
#include "game/key_anim.h"
struct P { int a, b; struct Vec3 v; float f14; float f18; };

void KeyAnim_Clear(struct ShapeKeyAnim *); struct P *KeyAnim_GetKey(int, int, void *); void KeyAnim_CheckKeys(struct ShapeKeyAnim *, int, int);
void EmitterShapeAnim_Init(struct ShapeKeyAnim *o, int k){ KeyAnim_Clear(o); if (k) { struct P *p = KeyAnim_GetKey(k, 0x1C, 0); o->size = p->v; o->f14 = p->f14; o->f18 = p->f18; KeyAnim_CheckKeys(o, k, 0x1C); } }
