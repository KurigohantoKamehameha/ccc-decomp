#ifndef GAME_TEXTURE_ANIM_FUNCS_H
#define GAME_TEXTURE_ANIM_FUNCS_H

typedef struct TextureKeyAnim TextureKeyAnim;

#ifdef __cplusplus
extern "C" {
#endif
void TextureAnim_Init(TextureKeyAnim *textureKeyAnim, int keys);
void TextureAnim_Update(TextureKeyAnim *textureKeyAnim, int keys);
#ifdef __cplusplus
}
#endif

#endif
