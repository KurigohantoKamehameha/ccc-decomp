extern "C" {
typedef struct O {
    char p[0x390];
    void *slot[3];
} O;

extern int BattleEffectLoader_FindHouguFieldId(O *, int);
extern void FieldMap_RequestPak(void *, int);

void BattleEffectLoader_RequestHouguFields(O *loader)
{
    int i;
    int k;
    for (i = 1; i < 3; i++) {
        if (loader->slot[i] && (k = BattleEffectLoader_FindHouguFieldId(loader, i != 1)) != -1)
            FieldMap_RequestPak(loader->slot[i], k);
    }
}
}
