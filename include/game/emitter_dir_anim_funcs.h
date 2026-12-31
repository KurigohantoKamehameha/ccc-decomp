#ifndef GAME_EMITTER_DIR_ANIM_FUNCS_H
#define GAME_EMITTER_DIR_ANIM_FUNCS_H

#include "game/addr.h"

typedef struct DirKeyAnim DirKeyAnim;

#ifdef __cplusplus
extern "C" {
#endif
void EmitterDirAnim_Init(DirKeyAnim *dirKeyAnim, int keys);
void EmitterDirAnim_Interpolate(void *anim, void *out, void *keys, unsigned char stride, void *current, float ratio);
void EmitterDirAnim_Update(void *anim, Addr keys);
#ifdef __cplusplus
}
#endif

#endif
