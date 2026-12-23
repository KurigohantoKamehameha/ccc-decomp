#include "game/vec.h"

struct O { int a, b; struct Vec3 f8; };
void KeyAnim_Clear(struct O *); char *KeyAnim_GetKey(int, int, void *); void KeyAnim_CheckKeys(struct O *, int, int);
void EmitterPosAnim_Init(struct O *o, int k){ KeyAnim_Clear(o); if (k) { o->f8 = *(struct Vec3 *)(KeyAnim_GetKey(k, 0x14, 0) + 8); KeyAnim_CheckKeys(o, k, 0x14); } }
