extern "C" int SeVoice_Find(int);

extern "C" int SeVoice_IsPlaying(int id)
{
    if (SeVoice_Find(id) == -1)
        return 0;
    return 1;
}
