#ifndef GAME_LIST_CURSOR_FUNCS_H
#define GAME_LIST_CURSOR_FUNCS_H

struct ListCursor;

extern "C" {
void *ListCursor_Ctor(void *cursor, int b, int c, int d);
void ListCursor_Dtor(void *p, int flag);
void ListCursor_Reset(ListCursor *cursor);
int ListCursor_Update(ListCursor *cursor, int count, int rows, unsigned char *wrapped);
}

#endif
