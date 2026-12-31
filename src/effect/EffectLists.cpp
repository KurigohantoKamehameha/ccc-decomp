#include "game/addr.h"
#include "game/battle_effect_globals.h"
#include "game/effect_list_funcs.h"
#include "game/effect_lists_funcs.h"
#include "game/effect_pack.h"
#include "game/effect_system_funcs.h"
#include "game/field_effect_globals.h"
#include "game/effect.h"

void *EffectLists_GetCurrent(void)
{
    int isBattle = EffectSystem_IsBattle();
    if (!(isBattle == 0)) {
        return (&g_BattleEffectList);
    }
    return (&g_FieldEffectList);
}

void EffectLists_Create(int isBattle)
{
    if (!(isBattle == 0)) {
        EffectList_Create((unsigned int *)(&g_BattleEffectList), 0x40);
        return;
    }
    EffectList_Create((unsigned int *)(&g_FieldEffectList), 0x40);
}

void EffectLists_Destroy(int isBattle)
{
    if (!(isBattle == 0)) {
        EffectList_Destroy((EffectList *)&g_BattleEffectList);
        return;
    }
    EffectList_Destroy((EffectList *)&g_FieldEffectList);
}

void *EffectLists_NewEffect(Addr data, Addr list, EffectPack *effectPack, int flag)
{
    Addr effectList = (Addr)EffectLists_GetCurrent();
    Effect *effect = (Effect *)EffectList_New((EffectList *)effectList, data, list, (Addr)effectPack, flag);
    if (effect == 0) {
        return effect;
    }
    effect->key = -1;
    effect->key2 = -1;
    effectPack->refCount = (effectPack->refCount + 1);
    return effect;
}

void EffectLists_Delete(Addr effect)
{
    if (effect == 0) {
        return;
    }
    EffectList_Delete((EffectList *)&g_FieldEffectList, (Effect *)effect);
    EffectList_Delete((EffectList *)&g_BattleEffectList, (Effect *)effect);
}

int EffectLists_GetCount(int arg0, int arg1)
{
    int countField = EffectList_GetCount((EffectList *)&g_FieldEffectList);
    int countInBattle = EffectList_GetCount((EffectList *)&g_BattleEffectList);
    return (countField + countInBattle);
}

void EffectLists_Update(float dt)
{
    EffectList_Update((EffectList *)g_FieldEffectList, dt);
    EffectList_Update((EffectList *)g_BattleEffectList, dt);
}

void EffectLists_DrawFront(int isBattle)
{
    if (!(isBattle == 0)) {
        EffectList_DrawFront((EffectList *)&g_BattleEffectList);
        return;
    }
    EffectList_DrawFront((EffectList *)&g_FieldEffectList);
}

void EffectLists_DrawBack(int isBattle)
{
    if (!(isBattle == 0)) {
        EffectList_DrawBack((EffectList *)&g_BattleEffectList);
        return;
    }
    EffectList_DrawBack((EffectList *)&g_FieldEffectList);
}

void EffectLists_DrawOverlay(int isBattle)
{
    if (!(isBattle == 0)) {
        EffectList_DrawOverlay((EffectList *)&g_BattleEffectList);
        return;
    }
    EffectList_DrawOverlay((EffectList *)&g_FieldEffectList);
}

int EffectLists_Contains(Addr effect)
{
    if (!(effect == 0)) {
        int isBattle = EffectSystem_IsBattle();
        if (!(isBattle == 0)) {
            int foundBattle = EffectList_Contains(&g_BattleEffectList, (void *)effect);
            if (!(foundBattle != 0)) {
                int foundField = EffectList_Contains(&g_FieldEffectList, (void *)effect);
                return foundField;
            }
            return 0x1;
        }
        int found = EffectList_Contains(&g_FieldEffectList, (void *)effect);
        return found;
    }
    return 0;
}

extern "C" {
unsigned short func_089560A4(char *p)
{
    return *(unsigned short *)(p - 4);
}
}
