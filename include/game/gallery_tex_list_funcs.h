#ifndef GAME_GALLERY_TEX_LIST_FUNCS_H
#define GAME_GALLERY_TEX_LIST_FUNCS_H

typedef struct GalleryTexList GalleryTexList;

#ifdef __cplusplus
extern "C" {
#endif
void GalleryTexList_Add(GalleryTexList *list, int textures, unsigned char flags);
void GalleryTexList_Clear(GalleryTexList *list);
void *GalleryTexList_Ctor(void *list, int b, int c, int d);
int GalleryTexList_GetCurrent(GalleryTexList *list);
#ifdef __cplusplus
}
#endif

#endif
