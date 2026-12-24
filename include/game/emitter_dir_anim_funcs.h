#ifndef GAME_EMITTER_DIR_ANIM_FUNCS_H
#define GAME_EMITTER_DIR_ANIM_FUNCS_H

typedef struct DirKeyAnim DirKeyAnim;

#ifdef __cplusplus
extern "C" {
#endif
void EmitterDirAnim_Init(DirKeyAnim *dirKeyAnim, int k);
void EmitterDirAnim_Interpolate(void *p, void *o, void *q, unsigned char m, void *c, float f);
void EmitterDirAnim_Update(void *o, int k);
#ifdef __cplusplus
}
#endif

#endif
