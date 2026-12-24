struct Particle {
    char pad00[0x7C];
    virtual ~Particle();
};

struct BattleEffects {
    char pad00[0x8C];
    char pak[0x40];
    char padCC[0x2C4];
    Particle *slots[3];
};

extern "C" const char s_effect_battle_eb_cmn_efp[25];
extern "C" void *ObjFile_FindDataByName(const char *, int, void *);
extern "C" void EffectSystem_RemovePack(void *);
extern "C" void BattleEffect_ReleaseHouguFields(void);
extern "C" void BattleEffect_ReleaseField(void);
extern "C" const char *BattleEffectPaths_GetCommonPak(void *);
extern "C" void Pak_Release(const char *);
extern "C" int ObjFile_ReleaseByFlags(unsigned int, unsigned int);
extern "C" void ObjFile_ReleaseFlag10(void);
extern "C" void Mem_Free(void *);

extern "C" void BattleEffect_Dtor(BattleEffects *effects, int flags)
{
    if (!effects)
        return;

    int i = 0;
    do {
        Particle *particle = effects->slots[i];
        if (particle) {
            delete particle;
            effects->slots[i] = 0;
        }
        ++i;
    } while (i < 3);

    void *data = ObjFile_FindDataByName(s_effect_battle_eb_cmn_efp, 0, 0);
    if (data)
        EffectSystem_RemovePack(data);

    BattleEffect_ReleaseHouguFields();
    BattleEffect_ReleaseField();
    Pak_Release(BattleEffectPaths_GetCommonPak(effects->pak));
    ObjFile_ReleaseByFlags(0x40000u, 0);
    ObjFile_ReleaseFlag10();
    if (flags & 1)
        Mem_Free(effects);
}
