#ifndef GAME_BG_PART_LIST_FUNCS_H
#define GAME_BG_PART_LIST_FUNCS_H

typedef struct BgPartList BgPartList;

#ifdef __cplusplus
extern "C" {
#endif
void BgPartList_Reserve(BgPartList *list, unsigned int n);
#ifdef __cplusplus
}
#endif

#endif
