#include "game/list_cursor_funcs.h"

void *ListCursor_Ctor(void *cursor, int b, int c, int d)
{
    ListCursor_Reset((ListCursor *)cursor);
    return cursor;
}
