#include "game/atrac.h"
#include "game/atrac_funcs.h"
#include "game/at3_globals.h"

extern "C" {
int sceAtracReleaseAtracID(int);

void Atrac_Close(Atrac *a)
{
    if (a->atracId >= 0) {
        sceAtracReleaseAtracID(a->atracId);
        a->atracId = -1;
    }
    if (a->f10 >= 0) {
        a->f10 = -1;
    }
    Atrac_CloseFile(a);
    g_At3Playing[a->channel] = 0;
    g_At3Stopping[a->channel] = 0;
    g_At3States[a->channel] = 0;
}
}
