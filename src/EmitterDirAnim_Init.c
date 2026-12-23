#include "game/vec.h"

struct O { int a, b; struct Vec3 f8; struct Vec3 f14; };
void KeyAnim_Clear(struct O *); char *KeyAnim_GetKey(int, int, void *); void KeyAnim_CheckKeys(struct O *, int, int);
void EmitterDirAnim_Init(struct O *o, int k){ KeyAnim_Clear(o); if (k) { o->f8 = *(struct Vec3 *)(KeyAnim_GetKey(k, 0x20, 0) + 8); o->f14 = *(struct Vec3 *)(KeyAnim_GetKey(k, 0x20, 0) + 0x14); KeyAnim_CheckKeys(o, k, 0x20); } }
