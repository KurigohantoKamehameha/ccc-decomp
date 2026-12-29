#ifndef GAME_SG_LIST_FUNCS_H
#define GAME_SG_LIST_FUNCS_H

typedef struct AssetSelection AssetSelection;
typedef struct GalleryList GalleryList;

#ifdef __cplusplus
extern "C" {
#endif
GalleryList *SgList_Ctor(GalleryList *list);
void SgList_Dtor(void *p, int flag);
GalleryList SgList_Get(void);
AssetSelection SgList_GetCurrent(void);
#ifdef __cplusplus
}
#endif

#endif
