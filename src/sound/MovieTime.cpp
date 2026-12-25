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

int MovieTime_Init(MovieTime *movieTime, int video, int audio, int capacity)
{
    I hn(capacity);
    R<MovieTime> hs(movieTime);
    void *buf;
    movieTime->video = video;
    movieTime->audio = audio;
    movieTime->buffer = (int *)0;
    buf = Heap_NewOrFail(Heap_Get(3), hn.v * 4, 2, 0x10, D_08A1D2C8, 0x9D);
    movieTime = hs.p;
    movieTime->buffer = (int *)buf;
    capacity = hn.v;
    if (buf == 0)
        return -1;
    movieTime->capacity = capacity;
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

int MovieTime_Release(void *movieTimeArg)
{
    O *movieTime = (O *)movieTimeArg;
    if (movieTime->buf) {
        R<O> r(movieTime);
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

unsigned int MovieTime_Push(MovieTime *movieTime, int time)
{
    int param_1 = (int)movieTime;
    unsigned int result;
    result = 0;
    if (time == (-1)) {
        time = (*((int *)(param_1 + 0x1c))) + g_MovieFrameTicks;
    }
    *((int *)(param_1 + 0x1c)) = time;
    *((int *)((*((int *)(param_1 + 8))) + (2 * ((*((int *)(param_1 + 0xc))) * 2)))) = time;
    *((int *)(param_1 + 0x14)) = (*((int *)(param_1 + 0x14))) + 1;
    *((int *)(param_1 + 0xc)) = ((*((int *)(param_1 + 0xc))) + 1) % (*((int *)(param_1 + 0x18)));
    return result;
}

int MovieTime_Pop(MovieTime *movieTime, unsigned int *outTime)
{
    int param_1 = (int)movieTime;
    *outTime = *(unsigned int *)(*(int *)(param_1 + 8) + *(int *)(param_1 + 0x10) * 4);
    *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + -1;
    *(int *)(param_1 + 0x10) = (*(int *)(param_1 + 0x10) + 1) % *(int *)(param_1 + 0x18);
    int result = 0;
    return result;
}

inline int GetRange(int diff)
{
    int result;
    if (diff >= -(g_MovieFrameTicks * 2) && diff <= g_MovieFrameTicks * 4)
        result = 1;
    else if (diff > g_MovieFrameTicks * 4)
        result = 2;
    else
        result = 4;
    return result;
}

int MovieTime_CompareAv(MovieTime *movieTime)
{
    int audioTime, videoTime, result;
    if (!((void *)movieTime->audio))
        result = 1;
    else if (!MovieAudio_GetCount((MovieAudio *)movieTime->audio) ||
             !MovieVideo_GetCount((MovieVideo *)movieTime->video))
        result = 1;
    else {
        MovieAudio_GetTime((MovieAudio *)movieTime->audio, &audioTime);
        MovieVideo_GetTime((MovieVideo *)movieTime->video, &videoTime);
        result = GetRange(audioTime - videoTime);
    }
    return result;
}
