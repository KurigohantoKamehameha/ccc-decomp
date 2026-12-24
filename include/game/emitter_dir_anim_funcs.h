#ifndef GAME_EMITTER_DIR_ANIM_FUNCS_H
#define GAME_EMITTER_DIR_ANIM_FUNCS_H

struct DirKeyAnim;

extern "C" {
void EmitterDirAnim_Init(DirKeyAnim *dirKeyAnim, int k);
void EmitterDirAnim_Interpolate(void *p, void *o, void *q, unsigned char m, void *c, float f);
void EmitterDirAnim_Update(void *o, int k);
}

#endif
