#include "game/value_anims.h"

extern "C" int KeyAnim_Clear(TextureKeyAnim *);
extern "C" TextureKey *KeyAnim_GetKey(int, int, int);
extern "C" int KeyAnim_CheckKeys(TextureKeyAnim *, int, int);

extern "C" void TextureAnim_Init(TextureKeyAnim *p0, int p1)
{
    KeyAnim_Clear(p0);
    if (!(p1 == 0)) {
        TextureKey *r1 = KeyAnim_GetKey(p1, 0xC, 0);
        p0->texture = r1->texture;
        p0->previousTexture = r1->previousTexture;
        p0->flags = ((p0->flags & -5) | (((r1->flags & 0xFF) & 0x1) << 2));
        KeyAnim_CheckKeys(p0, p1, 0xC);
    }
    return;
}
