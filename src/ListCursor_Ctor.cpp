#include "game/list_cursor_funcs.h"

void *ListCursor_Ctor(void *cursor)
{
    ListCursor_Reset((ListCursor *)cursor);
    return cursor;
}
