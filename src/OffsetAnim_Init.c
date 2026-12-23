#include "game/vec.h"

struct O { int a; char b0 : 2; char b2 : 1; char p[3]; struct Vec3 f8; };
void KeyAnim_Clear(struct O *); char *KeyAnim_GetKey(int, int, void *); void KeyAnim_CheckKeys(struct O *, int, int);
void OffsetAnim_Init(struct O *o, int k){ KeyAnim_Clear(o); if (k) { struct Vec3 *src = (struct Vec3 *)(KeyAnim_GetKey(k, 0x14, 0) + 8); o->f8 = *src; if (o->f8.x != 0.0f || o->f8.y != 0.0f || o->f8.z != 0.0f) o->b2 = 1; KeyAnim_CheckKeys(o, k, 0x14); } }
