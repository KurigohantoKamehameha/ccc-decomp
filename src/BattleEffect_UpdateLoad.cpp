struct S1 {
    char pad0[0x3AC];
    unsigned char loaded;
};

extern "C" char s_effect_battle_eb_cmn_efp[];
extern "C" int Pak_PendingCount();
extern "C" int ObjFile_FindDataByName(void *, int, int);
extern "C" int EffectSystem_AddPack(int, int, int);
extern "C" int BattleEffect_RequestHouguFields();
extern "C" int CharaAssets_Request();
extern "C" int CharaAssets_Update();

extern "C" void BattleEffect_UpdateLoad(void *p0Arg)
{
    S1 *p0 = (S1 *)p0Arg;
    int r0 = Pak_PendingCount();
    if (!(r0 != 0)) {
        int r1 = ObjFile_FindDataByName((&s_effect_battle_eb_cmn_efp), 0, 0);
        if (r1 != 0) {
            EffectSystem_AddPack(r1, 0, 0);
        }
        BattleEffect_RequestHouguFields();
        CharaAssets_Request();
        CharaAssets_Update();
        p0->loaded = 1;
    }
}
