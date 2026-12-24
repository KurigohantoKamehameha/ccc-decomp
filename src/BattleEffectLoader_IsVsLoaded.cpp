extern "C" int Pak_PendingCount(int);

extern "C" int BattleEffectLoader_IsVsLoaded(int a)
{
    if (!Pak_PendingCount(a))
        return 1;
    return 0;
}
