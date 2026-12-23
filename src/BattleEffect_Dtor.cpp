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

extern "C" const char D_089B0918[25];
extern "C" void *ObjFile_FindDataByName(const char *, int, void *);
extern "C" void EffectSystem_RemovePack(void *);
extern "C" void func_0883CBC0(void);
extern "C" void func_0883CB94(void);
extern "C" const char *func_0883C894(void *);
extern "C" void Pak_Release(const char *);
extern "C" int func_0890D438(unsigned int, unsigned int);
extern "C" void func_0890D56C(void);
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

    void *data = ObjFile_FindDataByName(D_089B0918, 0, 0);
    if (data)
        EffectSystem_RemovePack(data);

    func_0883CBC0();
    func_0883CB94();
    Pak_Release(func_0883C894(effects->pak));
    func_0890D438(0x40000u, 0);
    func_0890D56C();
    if (flags & 1)
        Mem_Free(effects);
}
