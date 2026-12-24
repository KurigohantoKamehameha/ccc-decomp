extern "C" {
extern int g_MovieHasAudio;
int MovieVideo_GetFreeCount(int);
int MovieAudio_GetFreeCount(int);
int MovieRing_IsFull(int);
int Movie_CheckReadDone(int);
void MovieSync_StartVideo(int);
void MovieSync_StartAudio(int);

int Movie_CheckBuffered(int *a, int b, int c)
{
    int r;
    if (g_MovieHasAudio == 1) {
        if ((!MovieVideo_GetFreeCount(a[0]) && !MovieAudio_GetFreeCount(a[1]) && MovieRing_IsFull(b)) ||
            Movie_CheckReadDone(c) == 1) {
            MovieSync_StartVideo(c);
            MovieSync_StartAudio(c);
            r = 1;
        } else {
            r = -1;
        }
    } else {
        if ((!MovieVideo_GetFreeCount(a[0]) && MovieRing_IsFull(b)) || Movie_CheckReadDone(c) == 1) {
            MovieSync_StartVideo(c);
            r = 1;
        } else {
            r = -1;
        }
    }
    return r;
}
}
