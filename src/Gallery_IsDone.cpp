#include "game/gallery_funcs.h"

extern "C" unsigned int g_Gallery;

int Gallery_IsDone(void)
{
    return g_Gallery < 1;
}
