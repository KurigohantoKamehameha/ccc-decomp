#ifndef GAME_SG_PACK_H
#define GAME_SG_PACK_H

typedef struct SgPack {
    char packPath[0x80];
    char texturePath[0x80];
    int imageId;
    int state;
} SgPack;

#endif
