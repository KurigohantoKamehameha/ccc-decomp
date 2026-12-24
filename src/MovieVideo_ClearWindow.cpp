extern "C" int MovieVideo_SetWindow(int, int, int);

extern "C" int MovieVideo_ClearWindow(int p0)
{
    MovieVideo_SetWindow(p0, 0, 0);
    return 0;
}
