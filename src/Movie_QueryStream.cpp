#include "game/movie_funcs.h"
#include "game/movie_globals.h"

#ifdef __cplusplus
extern "C" {
#endif
long long func_0897EACC(void *, long long, int);
long long func_0897EF9C(void *, long long, void *, long long);
int sceMpegQueryStreamOffset(void *, void *, void *);
int sceMpegQueryStreamSize(void *, void *);

int Movie_QueryStream(void *mpeg, int p1, int *size, int *offset)
{
    char buf[0x800];
    int r = 0;
    if (func_0897EACC((void *)g_MovieFile, 0LL, 0) < 0LL)
        r = -1;
    if (r != -1) {
        if ((int)func_0897EF9C((void *)g_MovieFile, 0x800, buf, 0x800) < 0x800)
            r = -1;
    }
    if (r != -1) {
        if (sceMpegQueryStreamOffset(mpeg, buf, offset) != 0)
            r = -1;
    }
    if (r != -1) {
        if (sceMpegQueryStreamSize(buf, size) != 0)
            r = -1;
    }
    if (r != -1) {
        if (func_0897EACC((void *)g_MovieFile, 0LL, 0) < 0LL)
            r = -1;
    }
    return r;
}
#ifdef __cplusplus
}
#endif
