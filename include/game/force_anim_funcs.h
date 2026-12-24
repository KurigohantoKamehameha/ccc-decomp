#ifndef GAME_FORCE_ANIM_FUNCS_H
#define GAME_FORCE_ANIM_FUNCS_H

struct ForceKey;
struct ForceKeyAnim;

extern "C" {
void ForceAnim_Init(void *s, void *a1);
void ForceAnim_Interpolate(ForceKeyAnim *forceKeyAnim, void *o, void *q, unsigned char m, ForceKey *forceKey, float f);
void ForceAnim_Update(ForceKeyAnim *forceKeyAnim, char *t);
}

#endif
