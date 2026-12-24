#ifndef GAME_ASSET_SELECTION_H
#define GAME_ASSET_SELECTION_H

typedef struct AssetSelection {
    int group;
    int level;
    int value;
    unsigned char unlocked;
    unsigned char cleared;
} AssetSelection;

#endif
