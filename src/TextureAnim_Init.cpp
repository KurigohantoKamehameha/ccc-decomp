#include "game/value_anims.h"

struct S1;

struct S1 { char pad0[0x3]; signed char flag; char pad4[0x4]; short texture; short previousTexture; };
extern "C" int KeyAnim_Clear(TextureKeyAnim*);
extern "C" S1* KeyAnim_GetKey(int, int, int);
extern "C" int KeyAnim_CheckKeys(TextureKeyAnim*, int, int);
extern "C" void TextureAnim_Init(TextureKeyAnim* p0, int p1){ KeyAnim_Clear(p0); if (!(p1 == 0)) { S1* r1 = KeyAnim_GetKey(p1, 0xC, 0); p0->texture = r1->texture; p0->previousTexture = r1->previousTexture; p0->flags = ((p0->flags & -5) | (((r1->flag & 0xFF) & 0x1) << 2)); KeyAnim_CheckKeys(p0, p1, 0xC); } return; }
