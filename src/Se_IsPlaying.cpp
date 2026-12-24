extern "C" int SeVoice_IsPlaying(int, int, int, int);
extern "C" int Se_IsPlaying(int a, int b, int c, int d)
{
    return SeVoice_IsPlaying(a, b, c, d);
}
