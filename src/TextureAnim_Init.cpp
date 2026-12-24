#include "game/value_anims.h"

extern "C" int KeyAnim_Clear(TextureKeyAnim *);
extern "C" TextureKey *KeyAnim_GetKey(int, int, int);
extern "C" int KeyAnim_CheckKeys(TextureKeyAnim *, int, int);

extern "C" void TextureAnim_Init(TextureKeyAnim *textureKeyAnim, int p1)
{
    KeyAnim_Clear(textureKeyAnim);
    if (!(p1 == 0)) {
        TextureKey *r1 = KeyAnim_GetKey(p1, 0xC, 0);
        textureKeyAnim->texture = r1->texture;
        textureKeyAnim->previousTexture = r1->previousTexture;
        textureKeyAnim->flags = ((textureKeyAnim->flags & -5) | (((r1->flags & 0xFF) & 0x1) << 2));
        KeyAnim_CheckKeys(textureKeyAnim, p1, 0xC);
    }
    return;
}
