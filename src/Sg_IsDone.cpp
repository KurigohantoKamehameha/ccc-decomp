extern "C" unsigned int g_Sg;

extern "C" int Sg_IsDone(void)
{
    return g_Sg < 1;
}
