#include "game/key_anim_funcs.h"
#include "game/particle_globals.h"
#include "game/texture_anim_funcs.h"
#include "game/value_anims.h"

void TextureAnim_Init(TextureKeyAnim *textureKeyAnim, int p1)
{
    KeyAnim_Clear((KeyAnim *)textureKeyAnim);
    if (!(p1 == 0)) {
        TextureKey *r1 = (TextureKey *)KeyAnim_GetKey(p1, 0xC, 0);
        textureKeyAnim->texture = r1->texture;
        textureKeyAnim->previousTexture = r1->previousTexture;
        textureKeyAnim->flags = ((textureKeyAnim->flags & -5) | (((r1->flags & 0xFF) & 0x1) << 2));
        KeyAnim_CheckKeys((KeyAnim *)textureKeyAnim, p1, 0xC);
    }
    return;
}

void TextureAnim_Update(TextureKeyAnim *textureKeyAnim, int p1)
{
    TextureKey *r0 = (TextureKey *)KeyAnim_AdvanceStep((KeyAnim *)textureKeyAnim, (void *)p1, 0xC, g_ParticleStep);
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
