#ifndef GAME_ANIM_ARC_ENTRY_FUNCS_H
#define GAME_ANIM_ARC_ENTRY_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
int *AnimArcEntry_Ctor(int *entry);
void AnimArcEntry_Dtor(void *entry, int flag);
#ifdef __cplusplus
}
#endif

#endif
