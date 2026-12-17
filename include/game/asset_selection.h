#ifndef GAME_ASSET_SELECTION_H
#define GAME_ASSET_SELECTION_H

typedef struct AssetSelection {
    int group;
    int index;
    int value;
    unsigned char valid;
    unsigned char used;
} AssetSelection;

#endif
