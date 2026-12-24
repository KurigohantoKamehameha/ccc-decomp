#ifndef GAME_SG_LIST_FUNCS_H
#define GAME_SG_LIST_FUNCS_H

struct GalleryList;

extern "C" {
void SgList_Dtor(void *p, int flag);
void SgList_Get(GalleryList *out);
}

#endif
