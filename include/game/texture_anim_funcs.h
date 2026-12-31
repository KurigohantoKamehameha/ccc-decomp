#ifndef GAME_TEXTURE_ANIM_FUNCS_H
#define GAME_TEXTURE_ANIM_FUNCS_H

#include "game/addr.h"

typedef struct TextureKeyAnim TextureKeyAnim;

#ifdef __cplusplus
extern "C" {
#endif
void TextureAnim_Init(TextureKeyAnim *textureKeyAnim, Addr keys);
void TextureAnim_Update(TextureKeyAnim *textureKeyAnim, Addr keys);
#ifdef __cplusplus
}
#endif

#endif
