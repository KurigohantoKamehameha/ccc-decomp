struct MovieVideo;
extern "C" int MovieVideo_SetWindow(int, int, int);

extern "C" int MovieVideo_ClearWindow(MovieVideo *movieVideo)
{
    MovieVideo_SetWindow((int)movieVideo, 0, 0);
    return 0;
}
