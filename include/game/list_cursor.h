#ifndef GAME_LIST_CURSOR_H
#define GAME_LIST_CURSOR_H


typedef struct ListCursor {
    int index;
    int row;
    unsigned char repeat;
    char pad9[0x3];
} ListCursor;

#endif
