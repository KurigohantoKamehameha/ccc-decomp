extern "C" unsigned int g_SgDir;

extern "C" int SgDir_IsDone(void)
{
    return g_SgDir < 1;
}
