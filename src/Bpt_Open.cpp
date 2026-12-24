extern "C" int g_Bpt;
extern "C" int Bpt_Start(int, int, int, int);

extern "C" void Bpt_Open(int p0, int p1)
{
    if (g_Bpt == 0) {
        return;
    }
    Bpt_Start(g_Bpt, p0, p1, p1);
}
