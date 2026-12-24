#include "game/movie_ring.h"
#include "game/movie_funcs.h"
#include "game/movie_ring_funcs.h"

extern "C" {
typedef struct Packet {
    char data[0x800];
} Packet;

int sceMpegRingbufferAvailableSize(void *);
int sceMpegRingbufferPut(void *, int, int);
void sceKernelDelayThread(int);
void sceKernelExitThread(int);

int Movie_FillRing(int argc, MovieRing **argp)
{
    int size = 0;
    MovieRing *p = *argp;
    int pos = 0;
    while (1) {
        MovieRing_UpdateState(p);
        if (MovieRing_GetState(p) == 3)
            break;
        size = sceMpegRingbufferAvailableSize(p->ring);
        if (MovieRing_GetState(p) == 1) {
            size = sceMpegRingbufferPut(p->ring, 0x20, size);
            if (size < 0) {
                MovieRing_SetState(p, 2);
                MovieRing_SetEndFlags(p);
                size = 0;
            }
            pos += (int)((Packet *)0 + size);
            size = p->packetCount;
        } else {
            size = p->packetCount;
        }
        if (pos == size && MovieRing_GetState(p) == 1) {
            MovieRing_SetState(p, 3);
            MovieRing_SetReadEnd(p);
            break;
        }
        sceKernelDelayThread(100);
    }
    sceKernelExitThread(0);
    return 0;
}
}
