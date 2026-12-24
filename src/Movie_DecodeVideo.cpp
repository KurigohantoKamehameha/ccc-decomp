#include "game/movie_time.h"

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
int MovieVideo_GetFreeCount(void *b);
int sceMpegGetAvcAu(void *mpeg, void *a, Au *au, int *attr);
void MovieVideo_GetWriteBuffer(void *b, int *out);
int sceMpegAvcDecodeYCbCr(void *mpeg, Au *au, int *buf, int *init);
int sceMpegAvcDecodeDetail(void *mpeg, Detail *d);
void MovieVideo_SetWindow(void *b, int w, int h);
void MovieTime_Push(MovieTime *c, int pts);
void MovieTime_Pop(MovieTime *c, int *out);
void MovieVideo_SetTime(void *b, int v);
void MovieVideo_Push(void *b);

int Movie_DecodeVideo(void *mpeg, void *st, MovieTime *movieTime)
{
    int buf;
    int x;
    int init;
    int attr;
    Detail d;
    int r;
    if (MovieVideo_GetFreeCount((void *)movieTime->video) == 0) {
        r = 1;
    } else if ((r = sceMpegGetAvcAu(mpeg, ((Stream *)st)->stream, ((Stream *)st)->au, &attr)) == 0) {
        MovieVideo_GetWriteBuffer((void *)movieTime->video, &buf);
        g_MovieDecodeTarget = buf;
        r = sceMpegAvcDecodeYCbCr(mpeg, ((Stream *)st)->au, &g_MovieDecodeTarget, &init);
        if (r == 0) {
            if (init != 0) {
                r = sceMpegAvcDecodeDetail(mpeg, &d);
                if (r != 0)
                    goto end;
            }
            MovieVideo_SetWindow((void *)movieTime->video, d.w, d.h);
            MovieTime_Push(movieTime, ((Stream *)st)->au->pts);
            r = 0;
            if (init == 1) {
                MovieTime_Pop(movieTime, &x);
                MovieVideo_SetTime((void *)movieTime->video, x);
                MovieVideo_Push((void *)movieTime->video);
                r = 0;
            }
        }
    }
end:
    return r;
}
}
