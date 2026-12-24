extern "C" int g_Sound;
extern "C" int Sound_PlaySeAtPos(int, int, int);

extern "C" int Sound_PlaySeAt(int p0, int p1)
{
    int r0 = Sound_PlaySeAtPos(g_Sound, p0, p1);
    return r0;
}
