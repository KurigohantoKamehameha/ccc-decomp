#include "game/movie_time.h"
#include "game/heap_funcs.h"
#include "game/movie_audio_funcs.h"
#include "game/movie_globals.h"
#include "game/movie_time_funcs.h"
#include "game/movie_video_funcs.h"

extern "C" {
extern float sceDisplayGetFramePerSec(void);
extern char D_08A1D2C8[];
}

template <class T> struct R {
    T *p;

    R(T *q) : p(q) {}
};

struct I {
    int v;

    I(int x) : v(x) {}
};

int MovieTime_Init(MovieTime *movieTime, int a, int b, int n)
{
    I hn(n);
    R<MovieTime> hs(movieTime);
    void *buf;
    movieTime->video = a;
    movieTime->audio = b;
    movieTime->buffer = (int *)0;
    buf = Heap_NewOrFail(Heap_Get(3), hn.v * 4, 2, 0x10, D_08A1D2C8, 0x9D);
    movieTime = hs.p;
    movieTime->buffer = (int *)buf;
    n = hn.v;
    if (buf == 0)
        return -1;
    movieTime->capacity = n;
    g_MovieFrameTicks = (int)(90000.0f / sceDisplayGetFramePerSec() * 2.0f);
    return 0;
}

int MovieTime_Reset(MovieTime *movieTime)
{
    movieTime->time = 0;
    MovieTime_ClearRing(movieTime);
    return 0;
}

struct O {
    int a, b;
    void *buf;
};

int MovieTime_Release(void *oArg)
{
    O *o = (O *)oArg;
    if (o->buf) {
        R<O> r(o);
        Heap_FreeOrFail(Heap_Get(3), r.p->buf);
        r.p->buf = 0;
    }
    return 0;
}

int MovieTime_ClearRing(MovieTime *movieTime)
{
    movieTime->writeIndex = 0;
    movieTime->readIndex = 0;
    movieTime->count = 0;
    return 0;
}

unsigned int MovieTime_Push(MovieTime *movieTime, int param_2)
{
    int param_1 = (int)movieTime;
    unsigned int new_var;
    new_var = 0;
    if (param_2 == (-1)) {
        param_2 = (*((int *)(param_1 + 0x1c))) + g_MovieFrameTicks;
    }
    *((int *)(param_1 + 0x1c)) = param_2;
    *((int *)((*((int *)(param_1 + 8))) + (2 * ((*((int *)(param_1 + 0xc))) * 2)))) = param_2;
    *((int *)(param_1 + 0x14)) = (*((int *)(param_1 + 0x14))) + 1;
    *((int *)(param_1 + 0xc)) = ((*((int *)(param_1 + 0xc))) + 1) % (*((int *)(param_1 + 0x18)));
    return new_var;
}

int MovieTime_Pop(MovieTime *movieTime, unsigned int *param_2)
{
    int param_1 = (int)movieTime;
    *param_2 = *(unsigned int *)(*(int *)(param_1 + 8) + *(int *)(param_1 + 0x10) * 4);
    *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + -1;
    *(int *)(param_1 + 0x10) = (*(int *)(param_1 + 0x10) + 1) % *(int *)(param_1 + 0x18);
    int r = 0;
    return r;
}

inline int GetRange(int d)
{
    int r;
    if (d >= -(g_MovieFrameTicks * 2) && d <= g_MovieFrameTicks * 4)
        r = 1;
    else if (d > g_MovieFrameTicks * 4)
        r = 2;
    else
        r = 4;
    return r;
}

int MovieTime_CompareAv(MovieTime *movieTime)
{
    int x, y, r;
    if (!((void *)movieTime->audio))
        r = 1;
    else if (!MovieAudio_GetCount((MovieAudio *)movieTime->audio) ||
             !MovieVideo_GetCount((MovieVideo *)movieTime->video))
        r = 1;
    else {
        MovieAudio_GetTime((MovieAudio *)movieTime->audio, &x);
        MovieVideo_GetTime((MovieVideo *)movieTime->video, &y);
        r = GetRange(x - y);
    }
    return r;
}
