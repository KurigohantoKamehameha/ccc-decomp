extern "C" void *g_Bpt;
extern "C" void Bpt_StartClose(void *);

extern "C" void Bpt_IsDone(void)
{
    if (g_Bpt)
        Bpt_StartClose(g_Bpt);
}
