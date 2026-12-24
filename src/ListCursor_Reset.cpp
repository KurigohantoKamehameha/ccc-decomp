#include "game/list_cursor.h"
#include "game/list_cursor_funcs.h"

void ListCursor_Reset(ListCursor *cursor)
{
    cursor->index = 0;
    cursor->row = 0;
    cursor->repeat = 0;
}
