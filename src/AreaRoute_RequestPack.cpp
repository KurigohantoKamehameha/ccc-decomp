#include "game/area_route.h"

extern "C" char D_089BB9D8[1];
extern "C" void func_08893FE4(int);
extern "C" void Pak_Request(const char *, int, int, int, int);
extern "C" void AreaRoute_RequestPack(struct AreaRoute *s){ s->state = 0; s->step = 10; func_08893FE4(0); Pak_Request(D_089BB9D8, 0, -1, 0, 0); }
