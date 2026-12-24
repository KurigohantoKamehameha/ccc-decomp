#ifndef GAME_LIST_CURSOR_FUNCS_H
#define GAME_LIST_CURSOR_FUNCS_H

typedef struct ListCursor ListCursor;

#ifdef __cplusplus
extern "C" {
#endif
void *ListCursor_Ctor(void *cursor, int b, int c, int d);
void ListCursor_Dtor(void *p, int flag);
void ListCursor_Reset(ListCursor *cursor);
int ListCursor_Update(ListCursor *cursor, int count, int rows, unsigned char *wrapped);
#ifdef __cplusplus
}
#endif

#endif
