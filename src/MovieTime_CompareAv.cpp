#include "game/movie_time.h"
#include "game/movie_audio_funcs.h"
#include "game/movie_time_funcs.h"
#include "game/movie_video_funcs.h"

extern "C" {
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

int MovieTime_CompareAv(MovieTime *movieTime)
{
    int x, y, r;
    if (!((void *)movieTime->audio))
        r = 1;
    else if (!MovieAudio_GetCount((MovieAudio *)movieTime->audio) || !MovieVideo_GetCount((MovieVideo *)movieTime->video))
        r = 1;
    else {
        MovieAudio_GetTime((MovieAudio *)movieTime->audio, &x);
        MovieVideo_GetTime((MovieVideo *)movieTime->video, &y);
        r = GetRange(x - y);
    }
    return r;
}
