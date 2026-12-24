#include "game/trigger_get.h"

extern "C" char D_089BC198[1];
extern "C" void LoadScreen_SetMode(int);
extern "C" void Pak_Request(const char *, int, int, int, int);

extern "C" void TriggerGet_RequestPack(TriggerGet *triggerGet)
{
    triggerGet->state = 0;
    triggerGet->step = 10;
    LoadScreen_SetMode(0);
    Pak_Request(D_089BC198, 0, -1, 0, 0);
}
