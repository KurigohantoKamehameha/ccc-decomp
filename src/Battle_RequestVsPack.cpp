extern "C" char D_089B097C[];
extern "C" int BattleEffectPaths_SetVs(int, void*);
extern "C" int BattleEffectPaths_GetVsPath(int);
extern "C" int Pak_Request(int, int, int, int, int);
extern "C" int Battle_RequestVsPack(int p0){ BattleEffectPaths_SetVs((p0 + 140), (&D_089B097C)); int r1 = BattleEffectPaths_GetVsPath((p0 + 140)); int r2 = Pak_Request(r1, 0, -1, 0, 0); return r2; }
