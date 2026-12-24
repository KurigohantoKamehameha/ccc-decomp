extern "C" void *g_Bpt;
extern "C" void Bpt_Reset(void *);

extern "C" void Bpt_Disable(void)
{
    if (g_Bpt)
        Bpt_Reset(g_Bpt);
}
