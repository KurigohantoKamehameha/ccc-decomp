#ifndef GAME_DUNGEON_ICON_H
#define GAME_DUNGEON_ICON_H

typedef struct DungeonIcon {
    int kind;
    int id;
    const char *filename;
    const char *name;
    unsigned int flags;
} DungeonIcon;

#endif
