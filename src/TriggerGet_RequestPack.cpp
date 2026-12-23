#include "game/trigger_get.h"

extern "C" char D_089BC198[1];
extern "C" void func_08893FE4(int);
extern "C" void Pak_Request(const char *, int, int, int, int);
extern "C" void TriggerGet_RequestPack(struct TriggerGet *s){ s->state = 0; s->step = 10; func_08893FE4(0); Pak_Request(D_089BC198, 0, -1, 0, 0); }
