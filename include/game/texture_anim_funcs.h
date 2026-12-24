#ifndef GAME_TEXTURE_ANIM_FUNCS_H
#define GAME_TEXTURE_ANIM_FUNCS_H

struct TextureKeyAnim;

extern "C" {
void TextureAnim_Init(TextureKeyAnim *textureKeyAnim, int p1);
void TextureAnim_Update(TextureKeyAnim *textureKeyAnim, int p1);
}

#endif
