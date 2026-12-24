extern "C" int g_PoemCurrent;

extern "C" int Poem_IsOpen(void)
{
    return g_PoemCurrent != 0;
}
