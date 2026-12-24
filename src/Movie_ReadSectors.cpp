#include "game/movie_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern void *g_MovieFile;
long long func_0897EF9C(void *, long long, void *, long long);

int Movie_ReadSectors(void *buf, int sectors, void *arg2)
{
    int size = 0x800;

    int n = (int)func_0897EF9C(g_MovieFile, sectors * size, buf, sectors * size);
    if (n < 0)
        return n;
    if (n % size)
        return -1;
    return n / size;
}
#ifdef __cplusplus
}
#endif
