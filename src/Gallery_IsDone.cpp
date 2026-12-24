extern "C" unsigned int g_Gallery;

extern "C" int Gallery_IsDone(void)
{
    return g_Gallery < 1;
}
