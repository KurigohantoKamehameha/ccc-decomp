#include "game/value_anims.h"
#include "game/key_anim_funcs.h"
#include "game/texture_anim_funcs.h"
#include "game/particle_globals.h"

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
