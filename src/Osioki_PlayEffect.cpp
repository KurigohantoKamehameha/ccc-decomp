extern "C" int g_Osioki;
extern "C" int Osioki_CreateEffect(int, int, int);

extern "C" void Osioki_PlayEffect(int kind)
{
    if (g_Osioki == 0) {
        return;
    }
    Osioki_CreateEffect(g_Osioki, kind, kind);
}
