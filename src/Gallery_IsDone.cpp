#include "game/gallery_funcs.h"
#include "game/gallery_globals.h"

int Gallery_IsDone(void)
{
    return (*(unsigned int *)&g_Gallery) < 1;
}
