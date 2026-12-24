extern "C" char s_pack_0000_btl_vs[];
extern "C" int BattleEffectPaths_SetVs(int, void *);
extern "C" int BattleEffectPaths_GetVsPath(int);
extern "C" int Pak_Request(int, int, int, int, int);

extern "C" int Battle_RequestVsPack(int p0)
{
    BattleEffectPaths_SetVs((p0 + 140), (&s_pack_0000_btl_vs));
    int r1 = BattleEffectPaths_GetVsPath((p0 + 140));
    int r2 = Pak_Request(r1, 0, -1, 0, 0);
    return r2;
}
