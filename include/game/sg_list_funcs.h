#ifndef GAME_SG_LIST_FUNCS_H
#define GAME_SG_LIST_FUNCS_H

typedef struct AssetSelection AssetSelection;
typedef struct GalleryList GalleryList;

#ifdef __cplusplus
extern "C" {
#endif
GalleryList *SgList_Ctor(void *s);
void SgList_Dtor(void *p, int flag);
void SgList_Get(GalleryList *out);
AssetSelection SgList_GetCurrent(void);
#ifdef __cplusplus
}
#endif

#endif
