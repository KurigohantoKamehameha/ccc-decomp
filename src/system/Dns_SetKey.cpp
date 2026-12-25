#include "game/dns_funcs.h"

extern "C" int sceIoIoctl(int, unsigned int, void *, int, void *, int);
extern "C" char g_DnsKey[];

int Dns_SetKey(int fd)
{
    int result = sceIoIoctl(fd, 0x04100001, g_DnsKey, 0x10, 0, 0);
    return result != 0 ? -1 : 0;
}
