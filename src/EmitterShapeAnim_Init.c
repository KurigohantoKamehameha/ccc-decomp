#include "game/vec.h"

struct P { int a, b; struct Vec3 v; float f14; float f18; };
struct O { int a, b; struct Vec3 f8; float f14; float f18; };
void KeyAnim_Clear(struct O *); struct P *KeyAnim_GetKey(int, int, void *); void KeyAnim_CheckKeys(struct O *, int, int);
void EmitterShapeAnim_Init(struct O *o, int k){ KeyAnim_Clear(o); if (k) { struct P *p = KeyAnim_GetKey(k, 0x1C, 0); o->f8 = p->v; o->f14 = p->f14; o->f18 = p->f18; KeyAnim_CheckKeys(o, k, 0x1C); } }
