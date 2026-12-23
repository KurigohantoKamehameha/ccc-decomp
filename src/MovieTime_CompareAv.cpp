#include "game/movie_time.h"

extern "C" {
int MovieAudio_GetCount(void *);
int MovieVideo_GetCount(void *);
int MovieAudio_GetTime(void *, int *);
int MovieVideo_GetTime(void *, int *);
extern int D_08ADFD54;
}
inline int GetRange(int d) {
    int r;
    if (d >= -(D_08ADFD54 * 2) && d <= D_08ADFD54 * 4) r = 1;
    else if (d > D_08ADFD54 * 4) r = 2;
    else r = 4;
    return r;
}
extern "C" int MovieTime_CompareAv(struct MovieTime *s) {
    int x, y, r;
    if (!((void *)s->audio)) r = 1;
    else if (!MovieAudio_GetCount(((void *)s->audio)) || !MovieVideo_GetCount(((void *)s->video))) r = 1;
    else {
        MovieAudio_GetTime(((void *)s->audio), &x);
        MovieVideo_GetTime(((void *)s->video), &y);
        r = GetRange(x - y);
    }
    return r;
}
