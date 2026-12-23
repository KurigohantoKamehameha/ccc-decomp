#include "game/vec.h"
#include "game/key_anim.h"
void KeyAnim_Clear(struct DirKeyAnim *); char *KeyAnim_GetKey(int, int, void *); void KeyAnim_CheckKeys(struct DirKeyAnim *, int, int);
void EmitterDirAnim_Init(struct DirKeyAnim *o, int k){ KeyAnim_Clear(o); if (k) { o->f8 = *(struct Vec3 *)(KeyAnim_GetKey(k, 0x20, 0) + 8); o->rotation = *(struct Vec3 *)(KeyAnim_GetKey(k, 0x20, 0) + 0x14); KeyAnim_CheckKeys(o, k, 0x20); } }
