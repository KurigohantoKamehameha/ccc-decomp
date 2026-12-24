extern "C" int g_Osioki;
extern "C" int Osioki_StartMode(int, int, int, int, int, int, int);

extern "C" void Osioki_SetMode(int kind, int p1, int p2, int p3)
{
    if (g_Osioki == 0) {
        return;
    }
    Osioki_StartMode(g_Osioki, kind, p1, p2, p3, p2, p3);
}
