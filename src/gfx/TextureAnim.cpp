#include "game/addr.h"
#include "game/key_anim_funcs.h"
#include "game/particle_globals.h"
#include "game/texture_anim_funcs.h"
#include "game/value_anims.h"

void TextureAnim_Init(TextureKeyAnim *textureKeyAnim, Addr keys)
{
    KeyAnim_Clear((KeyAnim *)textureKeyAnim);
    if (!(keys == 0)) {
        TextureKey *key = (TextureKey *)KeyAnim_GetKey(keys, 0xC, 0);
        textureKeyAnim->texture = key->texture;
        textureKeyAnim->previousTexture = key->previousTexture;
        textureKeyAnim->flags =
            ((textureKeyAnim->flags & ~TEXTURE_ANIM_DEPTH_TEST) | (((key->flags & 0xFF) & 0x1) << 2));
        KeyAnim_CheckKeys((KeyAnim *)textureKeyAnim, keys, 0xC);
    }
}

void TextureAnim_Update(TextureKeyAnim *textureKeyAnim, Addr keys)
{
    TextureKey *key = (TextureKey *)KeyAnim_AdvanceStep((KeyAnim *)textureKeyAnim, (void *)keys, 0xC, g_ParticleStep);
    if (!(key == 0)) {
        if (textureKeyAnim->texture != key->texture) {
            textureKeyAnim->texture = key->texture;
        } else {
        }
        if (textureKeyAnim->previousTexture != key->previousTexture) {
            textureKeyAnim->previousTexture = key->previousTexture;
        } else {
        }
        textureKeyAnim->flags =
            ((textureKeyAnim->flags & ~TEXTURE_ANIM_DEPTH_TEST) | (((key->flags & 0xFF) & 0x1) << 2));
    }
}
