#ifndef GAME_TEXTURE_ANIM_FUNCS_H
#define GAME_TEXTURE_ANIM_FUNCS_H

typedef struct TextureKeyAnim TextureKeyAnim;

#ifdef __cplusplus
extern "C" {
#endif
void TextureAnim_Init(TextureKeyAnim *textureKeyAnim, int p1);
void TextureAnim_Update(TextureKeyAnim *textureKeyAnim, int p1);
#ifdef __cplusplus
}
#endif

#endif
