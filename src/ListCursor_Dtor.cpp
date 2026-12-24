#include "game/list_cursor_funcs.h"
#include "game/mem_funcs.h"

void ListCursor_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
