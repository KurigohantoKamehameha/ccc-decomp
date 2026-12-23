extern "C" int BattleEffectPaths_GetVsPak(int);
extern "C" int Pak_Release(int);
extern "C" int BattleEffectLoader_ReleaseVs(int p0){ int r0 = BattleEffectPaths_GetVsPak((p0 + 140)); int r1 = Pak_Release(r0); return r1; }
