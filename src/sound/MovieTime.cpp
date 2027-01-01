#include "game/ref.h"
#include "game/addr.h"
#include "game/movie_time.h"
#include "game/heap_funcs.h"
#include "game/movie_audio_funcs.h"
#include "game/movie_globals.h"
#include "game/movie_time_funcs.h"
#include "game/movie_video_funcs.h"
#include "game/movie_video.h"

extern "C" {
extern float sceDisplayGetFramePerSec(void);
}

template <class T> struct R {
    REF(T) p;

    R(T *q) : p(q) {}
};

struct I {
    int v;

    I(int x) : v(x) {}
};

int MovieTime_Init(MovieTime *movieTime, Addr video, Addr audio, int capacity)
{
    I hn(capacity);
    R<MovieTime> hs(movieTime);
    void *buf;
    movieTime->video = video;
    movieTime->audio = audio;
    movieTime->buffer = (int *)0;
    buf = Heap_NewOrFail(Heap_Get(HEAP_GAME), hn.v * 4, 2, 0x10, HEAP_FILE, 0x9D);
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

int MovieTime_Release(void *movieTimeArg)
{
    MovieTime *movieTime = (MovieTime *)movieTimeArg;
    if (movieTime->buffer) {
        R<MovieTime> r(movieTime);
        Heap_FreeOrFail(Heap_Get(HEAP_GAME), r.p->buffer);
        r.p->buffer = 0;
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
    unsigned int result = 0;
    if (time == -1) {
        time = movieTime->time + g_MovieFrameTicks;
    }
    movieTime->time = time;
    movieTime->buffer[movieTime->writeIndex] = time;
    movieTime->count++;
    movieTime->writeIndex = (movieTime->writeIndex + 1) % movieTime->capacity;
    return result;
}

int MovieTime_Pop(MovieTime *movieTime, unsigned int *outTime)
{
    *outTime = movieTime->buffer[movieTime->readIndex];
    movieTime->count--;
    movieTime->readIndex = (movieTime->readIndex + 1) % movieTime->capacity;
    int result = 0;
    return result;
}

inline int GetRange(int diff)
{
    int result;
    if (diff >= -(g_MovieFrameTicks * 2) && diff <= g_MovieFrameTicks * 4)
        result = MOVIE_VIDEO_IN_SYNC;
    else if (diff > g_MovieFrameTicks * 4)
        result = MOVIE_VIDEO_LATE;
    else
        result = MOVIE_VIDEO_EARLY;
    return result;
}

int MovieTime_CompareAv(MovieTime *movieTime)
{
    int audioTime, videoTime, result;
    if (!((void *)AS_POINTER(movieTime->audio)))
        result = MOVIE_VIDEO_IN_SYNC;
    else if (!MovieAudio_GetCount((MovieAudio *)AS_POINTER(movieTime->audio)) ||
             !MovieVideo_GetCount((MovieVideo *)AS_POINTER(movieTime->video)))
        result = MOVIE_VIDEO_IN_SYNC;
    else {
        MovieAudio_GetTime((MovieAudio *)AS_POINTER(movieTime->audio), &audioTime);
        MovieVideo_GetTime((MovieVideo *)AS_POINTER(movieTime->video), &videoTime);
        result = GetRange(audioTime - videoTime);
    }
    return result;
}
