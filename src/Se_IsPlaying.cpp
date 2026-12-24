extern "C" int SeVoice_IsPlaying(int, int, int, int);

extern "C" int Se_IsPlaying(int id, int b, int c, int d)
{
    return SeVoice_IsPlaying(id, b, c, d);
}
