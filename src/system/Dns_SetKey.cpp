#include "game/dns_funcs.h"

extern "C" int sceIoIoctl(int, unsigned int, void *, int, void *, int);
extern "C" char D_089BE5B0[];

int Dns_SetKey(int fd)
{
    int result = sceIoIoctl(fd, 0x04100001, D_089BE5B0, 0x10, 0, 0);
    return result != 0 ? -1 : 0;
}
