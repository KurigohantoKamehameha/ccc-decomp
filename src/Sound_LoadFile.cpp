#include "game/file_funcs.h"
#include "game/sound_funcs.h"

void *Sound_LoadFile(void *x, char *src)
{
    return File_Load(src, 0, 0, -1, 0, 0);
}
