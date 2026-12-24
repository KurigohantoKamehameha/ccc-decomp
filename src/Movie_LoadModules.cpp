#include "game/movie_funcs.h"

extern "C" int sceUtilityLoadModule(int);

int Movie_LoadModules(void)
{
    int r0 = sceUtilityLoadModule(0x303);
    if (r0 >= 0) {
        return 0;
    }
    return -1;
}
