extern "C" int BattleEffectPaths_GetCommon(int);
extern "C" int Pak_Request(int, int, int, int, int);
extern "C" int BattleEffectLoader_RequestCommon(int p0){ int r0 = BattleEffectPaths_GetCommon((p0 + 140)); int r1 = Pak_Request(r0, 0, -1, 0, 0); return r1; }
