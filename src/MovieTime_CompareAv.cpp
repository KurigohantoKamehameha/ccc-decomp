#include "game/movie_time.h"

extern "C" {
int MovieAudio_GetCount(void *);
int MovieVideo_GetCount(void *);
int MovieAudio_GetTime(void *, int *);
int MovieVideo_GetTime(void *, int *);
extern int g_MovieFrameTicks;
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

extern "C" int MovieTime_CompareAv(struct MovieTime *s)
{
    int x, y, r;
    if (!((void *)s->audio))
        r = 1;
    else if (!MovieAudio_GetCount(((void *)s->audio)) || !MovieVideo_GetCount(((void *)s->video)))
        r = 1;
    else {
        MovieAudio_GetTime(((void *)s->audio), &x);
        MovieVideo_GetTime(((void *)s->video), &y);
        r = GetRange(x - y);
    }
    return r;
}
