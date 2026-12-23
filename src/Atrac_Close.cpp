#include "game/atrac.h"

extern "C" {


extern unsigned char g_At3Playing[1];
extern unsigned char g_At3Stopping[1];
extern int g_At3States[1];
int sceAtracReleaseAtracID(int);
void Atrac_CloseFile(Atrac *);
void Atrac_Close(Atrac *a) {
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
