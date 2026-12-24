#ifndef GAME_STRING_LIST_H
#define GAME_STRING_LIST_H
typedef struct StringListEntry {
    int id;
    char text[0x40];
} StringListEntry;
typedef struct StringList {
    int count;
    StringListEntry *entries;
} StringList;
#endif
