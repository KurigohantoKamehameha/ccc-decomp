extern "C" int g_Osioki;
extern "C" int Osioki_ApplyDamage(int, int, int);

extern "C" void Osioki_Damage(int p0)
{
    if (g_Osioki == 0) {
        return;
    }
    Osioki_ApplyDamage(g_Osioki, p0, p0);
}
