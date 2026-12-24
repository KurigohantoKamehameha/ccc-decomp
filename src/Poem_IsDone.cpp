extern "C" unsigned int g_Poem;

extern "C" int Poem_IsDone(void)
{
    return g_Poem < 1;
}
