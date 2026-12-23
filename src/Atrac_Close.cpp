#include "game/atrac.h"

extern "C" {


extern unsigned char D_08ADFB70[1];
extern unsigned char D_08ADFB72[1];
extern int D_08ADFB88[1];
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
    D_08ADFB70[a->channel] = 0;
    D_08ADFB72[a->channel] = 0;
    D_08ADFB88[a->channel] = 0;
}

}
