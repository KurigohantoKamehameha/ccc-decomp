#ifndef GAME_BG_ANIM_PART_LIST_FUNCS_H
#define GAME_BG_ANIM_PART_LIST_FUNCS_H

typedef struct BgAnimPartList BgAnimPartList;

#ifdef __cplusplus
extern "C" {
#endif
void BgAnimPartList_Reserve(BgAnimPartList *list, unsigned int n);
#ifdef __cplusplus
}
#endif

#endif
