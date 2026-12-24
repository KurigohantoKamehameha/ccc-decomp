#ifndef GAME_GALLERY_TEX_LIST_H
#define GAME_GALLERY_TEX_LIST_H

typedef struct GalleryTexList {
    int textures[4];
    unsigned char flags[4];
    int count;
    int current;
    unsigned char f1C;
} GalleryTexList;

#endif
