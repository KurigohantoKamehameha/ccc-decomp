#include "game/beginning.h"

extern "C" void LoadScreen_SetMode(int);
extern "C" char D_089BC3E0[1];
extern "C" void Pak_Request(const char *, void *, int, void *, void *);

extern "C" void Beginning_RequestPack(Beginning *s)
{
    s->state = 0;
    s->step = 0xA;
    LoadScreen_SetMode(1);
    Pak_Request(D_089BC3E0, 0, -1, 0, 0);
}
