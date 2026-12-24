#include "game/movie_audio_funcs.h"
#include "game/movie_funcs.h"
#include "game/movie_ring_funcs.h"
#include "game/movie_sync_funcs.h"
#include "game/movie_video_funcs.h"
#include "game/movie_globals.h"

extern "C" {

int Movie_CheckBuffered(int *a, int b, int c)
{
    int r;
    if (g_MovieHasAudio == 1) {
        if ((!MovieVideo_GetFreeCount((MovieVideo *)a[0]) && !MovieAudio_GetFreeCount((MovieAudio *)a[1]) && MovieRing_IsFull((MovieRing *)b)) ||
            Movie_CheckReadDone((void *)c) == 1) {
            MovieSync_StartVideo((MovieSync *)c);
            MovieSync_StartAudio((MovieSync *)c);
            r = 1;
        } else {
            r = -1;
        }
    } else {
        if ((!MovieVideo_GetFreeCount((MovieVideo *)a[0]) && MovieRing_IsFull((MovieRing *)b)) || Movie_CheckReadDone((void *)c) == 1) {
            MovieSync_StartVideo((MovieSync *)c);
            r = 1;
        } else {
            r = -1;
        }
    }
    return r;
}
}
