#include "game/value_anims.h"

extern "C" float g_ParticleStep;
extern "C" TextureKey *KeyAnim_AdvanceStep(TextureKeyAnim *, int, int, float);

extern "C" void TextureAnim_Update(TextureKeyAnim *textureKeyAnim, int p1)
{
    TextureKey *r0 = KeyAnim_AdvanceStep(textureKeyAnim, p1, 0xC, g_ParticleStep);
    if (!(r0 == 0)) {
        if (textureKeyAnim->texture != r0->texture) {
            textureKeyAnim->texture = r0->texture;
        } else {
        }
        if (textureKeyAnim->previousTexture != r0->previousTexture) {
            textureKeyAnim->previousTexture = r0->previousTexture;
        } else {
        }
        textureKeyAnim->flags = ((textureKeyAnim->flags & -5) | (((r0->flags & 0xFF) & 0x1) << 2));
    }
    return;
}
