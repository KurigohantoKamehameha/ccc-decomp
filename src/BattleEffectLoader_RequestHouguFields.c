typedef struct O { char p[0x390]; void *slot[3]; } O;
extern int BattleEffectLoader_FindHouguFieldId(O *, int);
extern void FieldMap_RequestPak(void *, int);
void BattleEffectLoader_RequestHouguFields(O *o)
{
    int i;
    int k;
    for (i = 1; i < 3; i++) {
        if (o->slot[i] && (k = BattleEffectLoader_FindHouguFieldId(o, i != 1)) != -1) FieldMap_RequestPak(o->slot[i], k);
    }
}
