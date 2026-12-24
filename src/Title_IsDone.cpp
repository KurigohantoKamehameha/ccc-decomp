#include "game/title_screen.h"
#include "game/title_funcs.h"
#include "game/title_globals.h"

int Title_IsDone(void)
{
    if (g_Title == 0) {
        return 0;
    }
    return (g_Title->flags & 1);
}
