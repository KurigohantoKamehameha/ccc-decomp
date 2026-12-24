extern "C" int Effect_FreeTracks(int, int, int, int);

extern "C" int Effect_ClearTracksOf(int a, int b, int c, int d)
{
    return Effect_FreeTracks(a, b, c, d);
}
