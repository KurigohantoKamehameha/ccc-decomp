#include "game/movie_time.h"
#include "game/movie_funcs.h"
#include "game/movie_time_funcs.h"
#include "game/movie_video_funcs.h"

extern "C" {
typedef struct Au {
    int f0;
    int pts;
} Au;

typedef struct Stream {
    void *stream;
    Au *au;
} Stream;

typedef struct Detail {
    int f0;
    int f4;
    int w;
    int h;
    int f10[12];
} Detail;

extern int g_MovieDecodeTarget;
int sceMpegGetAvcAu(void *mpeg, void *a, Au *au, int *attr);
int sceMpegAvcDecodeYCbCr(void *mpeg, Au *au, int *buf, int *init);
int sceMpegAvcDecodeDetail(void *mpeg, Detail *d);

int Movie_DecodeVideo(void *mpeg, void *st, MovieTime *movieTime)
{
    int buf;
    int x;
    int init;
    int attr;
    Detail d;
    int r;
    if (MovieVideo_GetFreeCount((MovieVideo *)movieTime->video) == 0) {
        r = 1;
    } else if ((r = sceMpegGetAvcAu(mpeg, ((Stream *)st)->stream, ((Stream *)st)->au, &attr)) == 0) {
        MovieVideo_GetWriteBuffer((void *)movieTime->video, (unsigned int *)&buf);
        g_MovieDecodeTarget = buf;
        r = sceMpegAvcDecodeYCbCr(mpeg, ((Stream *)st)->au, &g_MovieDecodeTarget, &init);
        if (r == 0) {
            if (init != 0) {
                r = sceMpegAvcDecodeDetail(mpeg, &d);
                if (r != 0)
                    goto end;
            }
            MovieVideo_SetWindow((MovieVideo *)movieTime->video, d.w, d.h);
            MovieTime_Push(movieTime, ((Stream *)st)->au->pts);
            r = 0;
            if (init == 1) {
                MovieTime_Pop(movieTime, (unsigned int *)&x);
                MovieVideo_SetTime((MovieVideo *)movieTime->video, x);
                MovieVideo_Push((void *)movieTime->video);
                r = 0;
            }
        }
    }
end:
    return r;
}
}
