#ifndef GAME_ANIM_ARC_HEADER_FUNCS_H
#define GAME_ANIM_ARC_HEADER_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
int *AnimArcHeader_Ctor(int *header);
void AnimArcHeader_Dtor(void *header, int flag);
#ifdef __cplusplus
}
#endif

#endif
