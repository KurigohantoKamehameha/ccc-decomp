#include "game/title_funcs.h"

extern "C" char D_08A1FB54[];
extern "C" int Pak_Release(void *);

void Title_ReleasePack(void)
{
    Pak_Release(D_08A1FB54);
}
