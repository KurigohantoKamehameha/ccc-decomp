#include "game/battle_effect_globals.h"
#include "game/effect_list_funcs.h"
#include "game/effect_lists_funcs.h"
#include "game/effect_pack.h"
#include "game/effect_system_funcs.h"
#include "game/field_effect_globals.h"
#include "game/field_obj.h"

void *EffectLists_GetCurrent(void)
{
    int r0 = EffectSystem_IsBattle();
    if (!(r0 == 0)) {
        return (&g_BattleEffectList);
    }
    return (&g_FieldEffectList);
}

void EffectLists_Create(int p0)
{
    if (!(p0 == 0)) {
        EffectList_Create((unsigned int *)(&g_BattleEffectList), 0x40);
        return;
    }
    EffectList_Create((unsigned int *)(&g_FieldEffectList), 0x40);
}

void EffectLists_Destroy(int p0)
{
    if (!(p0 == 0)) {
        EffectList_Destroy((EffectList *)(&g_BattleEffectList));
        return;
    }
    EffectList_Destroy((EffectList *)(&g_FieldEffectList));
}

void *EffectLists_NewEffect(int p0, int p1, EffectPack *effectPack, int p3)
{
    int r0 = (int)EffectLists_GetCurrent();
    FieldObj *r1 = (FieldObj *)EffectList_New((EffectList *)r0, p0, p1, (int)effectPack, p3);
    if (r1 == 0) {
        return r1;
    }
    r1->attachActorId = -1;
    r1->attachBone = -1;
    effectPack->refCount = (effectPack->refCount + 1);
    return r1;
}

void EffectLists_Delete(int p0)
{
    if (p0 == 0) {
        return;
    }
    EffectList_Delete((EffectList *)(&g_FieldEffectList), (Effect *)p0);
    EffectList_Delete((EffectList *)(&g_BattleEffectList), (Effect *)p0);
    return;
}

int EffectLists_GetCount(int arg0, int arg1)
{
    int r0 = EffectList_GetCount((EffectList *)(&g_FieldEffectList));
    int r1 = EffectList_GetCount((EffectList *)(&g_BattleEffectList));
    return (r0 + r1);
}

void EffectLists_Update(float v)
{
    EffectList_Update((EffectList *)g_FieldEffectList, v);
    EffectList_Update((EffectList *)g_BattleEffectList, v);
}

void EffectLists_DrawFront(int p0)
{
    if (!(p0 == 0)) {
        EffectList_DrawFront((EffectList *)(&g_BattleEffectList));
        return;
    }
    EffectList_DrawFront((EffectList *)(&g_FieldEffectList));
}

void EffectLists_DrawBack(int p0)
{
    if (!(p0 == 0)) {
        EffectList_DrawBack((EffectList *)(&g_BattleEffectList));
        return;
    }
    EffectList_DrawBack((EffectList *)(&g_FieldEffectList));
}

void EffectLists_DrawOverlay(int p0)
{
    if (!(p0 == 0)) {
        EffectList_DrawOverlay((EffectList *)(&g_BattleEffectList));
        return;
    }
    EffectList_DrawOverlay((EffectList *)(&g_FieldEffectList));
}

int EffectLists_Contains(int effect)
{
    if (!(effect == 0)) {
        int r0 = EffectSystem_IsBattle();
        if (!(r0 == 0)) {
            int r2 = EffectList_Contains((&g_BattleEffectList), (void *)effect);
            if (!(r2 != 0)) {
                int r3 = EffectList_Contains((&g_FieldEffectList), (void *)effect);
                return r3;
            }
            return 0x1;
        }
        int r1 = EffectList_Contains((&g_FieldEffectList), (void *)effect);
        return r1;
    }
    return 0;
}

extern "C" {
extern unsigned short func_089560A4(char *p)
{
    return *(unsigned short *)(p - 4);
}
}
