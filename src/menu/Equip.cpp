#include "game/actor_funcs.h"
#include "game/actor_kinds.h"
#include "game/cha_data_funcs.h"
#include "game/chara_funcs.h"
#include "game/equip_funcs.h"
#include "game/equip_global_funcs.h"
#include "game/equip_globals.h"
#include "game/equip_menu.h"
#include "game/file_ref_funcs.h"
#include "game/flag_funcs.h"
#include "game/game_flags.h"
#include "game/item_funcs.h"
#include "game/item_param.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/master_funcs.h"
#include "game/mem_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/number_funcs.h"
#include "game/pak_funcs.h"
#include "game/res_table_funcs.h"
#include "game/save.h"
#include "game/screen_state.h"
#include "game/shop_funcs.h"
#include "game/skill_data_funcs.h"
#include "game/skill_funcs.h"
#include "game/story_flags.h"
#include "game/task_funcs.h"
#include "game/tex_bank_funcs.h"

extern "C" {
extern char g_EquipEffectText[0x100];
extern char g_EquipEffectDigits[8];
extern char g_EquipEffectWideDigits[8];
extern short *g_FullWidthDigits;
extern const char s_master_mp_up_fmt[1], s_interface_equip_msg_bin[1], s_interface_equip_equip_all_00_dat[1],
    s_interface_equip_0000_mob[1], s_interface_equip_equip_00_txb[1], s_fmt_02d_4[1], s_fmt_03d[1];
extern char s_pack_equip[], s_pack_equip_pak[];
extern const ScreenStateFunc Equip_Unload_method, EquipMenu_UpdateMain_method, EquipMenu_ReleasePack_method;
}

EquipParam *Equip_Find(int a, int b)
{
    for (int i = 0; i < g_EquipTable->count; i++) {
        if (g_EquipTable->items[i].category == a && g_EquipTable->items[i].id == b)
            return &g_EquipTable->items[i];
    }
    return 0;
}

EquipParam *Equip_GetByIndex(unsigned int id)
{
    unsigned int n = 0;
    int i;
    for (i = 0; i < g_EquipTable->count; i++) {
        if (n == id)
            return &g_EquipTable->items[i];
        n++;
    }
    return 0;
}

int Equip_CountOwned(void)
{
    int base = Item_Count();
    int end = base + g_EquipTable->count;
    int k = 0;
    int i;
    for (i = base; i < end; i++) {
        if (g_Save.inv[i].count && Equip_GetByIndex(i - base))
            k++;
    }
    return k;
}

void *Equip_GetOwnedAt(int n, int *count)
{
    int base = Item_Count();
    int end = base + g_EquipTable->count;
    int i, k = 0;
    for (i = base; i < end; i++) {
        if (g_Save.inv[i].count) {
            void *equip = Equip_GetByIndex(i - base);
            if (equip) {
                if (k == n) {
                    if (count)
                        *count = g_Save.inv[i].count;
                    return equip;
                }
                k++;
            }
        }
    }
    return 0;
}

void Equip_RequestPack(void)
{
    if (g_EquipPackRequested != 0) {
        return;
    }
    g_EquipPackRequested = (g_EquipPackRequested + 1);
    Pak_Request((const char *)&s_pack_equip, 0, -1, 0, 0);
}

void Equip_ReleasePack(void)
{
    Pak_ReleaseByName((int)(&s_pack_equip_pak));
    Pak_Release((int)(&s_pack_equip_pak));
    g_EquipPackRequested = 0;
}

void Equip_LoadAssets(EquipMenu *menu)
{
    switch (menu->state.phase) {
    case 0: {
        g_EquipText.data = 0;
        g_EquipText.size = 0;
        if (!LayoutRes_Load(s_interface_equip_equip_all_00_dat, 0x413, (int)1)) {
            Task_SetState(&menu->state, Equip_Unload_method, 0);
        }
        if (!ResTable_Add(s_interface_equip_0000_mob, 0x413)) {
            Task_SetState(&menu->state, Equip_Unload_method, 0);
        }
        if (!TexBank_Load((char *)s_interface_equip_equip_00_txb, 0x132, 0)) {
            Task_SetState(&menu->state, Equip_Unload_method, 0);
        }
        if (!FileRef_Load((int)s_interface_equip_msg_bin, (FileRef *)&g_EquipText.data, (int)&g_EquipText.size)) {
            Task_SetState(&menu->state, Equip_Unload_method, 0);
        }
        Task_SetPhase(&menu->state, 1);
        break;
    }
    case 1: {
        FileRef_Set((PopupDialog *)((AssetBuffer *)&menu->text), (int)g_EquipText.data, g_EquipText.size);
        Task_SetState(&menu->state, EquipMenu_UpdateMain_method, 0);
        break;
    }
    }
}

void Equip_Unload(EquipMenu *menu)
{
    MenuIndicator_Release(&menu->indicator);
    Layout_Release((Layout *)(void *)(((int)&menu->layout)));
    FileRef_Free((FileRef *)&g_EquipText);
    TexBank_Free(0x132);
    ResTable_Remove(0x413);
    LayoutRes_Unload(0x413);
    Task_SetState(&menu->state, EquipMenu_ReleasePack_method, 0);
}

int Equip_CountOwnedValid(void)
{
    int ownedCount;
    int owned;
    int iVar3;
    int iVar4;

    iVar4 = 0;
    ownedCount = Equip_CountOwned();
    iVar3 = 0;
    if (iVar3 < ownedCount) {
        do {
            owned = (int)Equip_GetOwnedAt(iVar3, 0);
            if (owned != 0) {
                iVar4 = iVar4 + 1;
            }
            iVar3 = iVar3 + 1;
        } while (iVar3 < ownedCount);
    }
    return iVar4;
}

int Equip_ListOwned(EquipEntry *out, int max, int skip)
{
    if (!(out) || max <= 0)
        return 0;
    int n = 0;
    int count = Equip_CountOwned();
    for (int i = 0; i < count; i++) {
        EquipParam *equip = (EquipParam *)Equip_GetOwnedAt(i, 0);
        if (!equip)
            continue;
        if (--skip >= 0)
            continue;
        out[n].param = *equip;
        out[n].count = Equip_GetOwnedCount(equip);
        if (++n >= max)
            break;
    }
    return n;
}

extern "C" unsigned int Equip_GetOwnedCount(EquipParam *equip)
{
    if (!equip)
        return 0;
    bool found = false;
    int count = 0;
    int ownedCount = Equip_CountOwned();
    for (int i = 0; i < ownedCount; i++) {
        EquipParam *owned = (EquipParam *)Equip_GetOwnedAt(i, &count);
        if (owned && owned->category == equip->category && owned->id == equip->id) {
            found = true;
            break;
        }
    }
    return found ? count : 0;
}

int Equip_TrySetSlot0(EquipParam *equip)
{
    int isNotEquipped = Equip_IsNotEquipped((EquipEntry *)equip);
    if (isNotEquipped == 0) {
        return 0;
    }
    int r1 = Equip_SetSlot0(equip->category, equip->id);
    return r1;
}

int Equip_TrySetSlot1(EquipParam *equip)
{
    int isNotEquipped = Equip_IsNotEquipped((EquipEntry *)equip);
    if (isNotEquipped == 0) {
        return 0;
    }
    int r1 = Equip_SetSlot1(equip->category, equip->id);
    return r1;
}

int Equip_SetSlot0(int equip0Category, int equip0Id)
{
    void *act;
    if (Equip_IsSlot0Locked())
        return 0;
    g_Save.equip0Category = equip0Category;
    g_Save.equip0Id = equip0Id;
    act = Actor_FindByKind(ACTOR_KIND_PLAYER);
    if (act)
        Master_SetEquip((Actor *)act, 0, equip0Category, equip0Id, (g_GameState.flags & GAME_DUNGEON) != 0);
    return 1;
}

void Equip_ClearSlot0(void)
{
    g_Save.equip0Category = -1;
    g_Save.equip0Id = -1;
    Actor *player = Actor_FindByKind(ACTOR_KIND_PLAYER);
    if (player)
        Master_ClearEquip(player, 0, (g_GameState.flags & GAME_DUNGEON) != 0);
}

void Equip_ClearSlot1(void)
{
    g_Save.equip1Category = -1;
    g_Save.equip1Id = -1;
    Actor *player = Actor_FindByKind(ACTOR_KIND_PLAYER);
    if (player)
        Master_ClearEquip(player, 1, (g_GameState.flags & GAME_DUNGEON) != 0);
}

int Equip_GetSlot0(void)
{
    int result = (int)Equip_Find(g_Save.equip0Category, g_Save.equip0Id);
    return result;
}

int Equip_GetSlot1(void)
{
    int result = (int)Equip_Find(g_Save.equip1Category, g_Save.equip1Id);
    return result;
}

extern "C" unsigned char Equip_IsSame(EquipParam *equip, int *other)
{
    if (!equip || !other)
        return 0;
    unsigned int same = 0;
    if (equip->category == other[0] && equip->id == other[1])
        same = 1;
    return same;
}

int Equip_IsNotEquipped(EquipEntry *equipEntry)
{
    if (equipEntry == 0) {
        return 0;
    }
    int slot0 = Equip_GetSlot0();
    int slot1 = Equip_GetSlot1();
    int r2 = Equip_IsSame((EquipParam *)slot0, (int *)equipEntry);
    if (r2 != 0) {
        return 0;
    }
    int r3 = Equip_IsSame((EquipParam *)slot1, (int *)equipEntry);
    if (r3 != 0) {
        return 0;
    }
    return 1;
}

int Equip_IsEquipped(EquipEntry *entry)
{
    EquipParam *slot0;
    EquipParam *slot1;
    if (entry) {
        slot0 = (EquipParam *)Equip_GetSlot0();
        slot1 = (EquipParam *)Equip_GetSlot1();
        if (Equip_IsSame(slot0, (int *)entry) || Equip_IsSame(slot1, (int *)entry))
            return 1;
    }
    return 0;
}

int Equip_IsSlot0Locked(void)
{
    int result = Flag_Get(FLAG_EQUIP_SLOT0_LOCKED);
    if (result == 0) {
        return 0;
    }
    return 1;
}

int Equip_IsSlot1Locked(void)
{
    int result = Flag_Get(FLAG_EQUIP_SLOT1_LOCKED);
    if (result == 0) {
        return 0;
    }
    return 1;
}

int Equip_GetSkillName(EquipParam *equip)
{
    if (equip == 0) {
        return 0;
    }
    int result = (int)ChaData_Text0(equip->skill1);
    return result;
}

struct S2 {
    int text;
};

struct S3 {
    int text;
};

struct S4 {
    int text;
};

void Equip_GetSkillTexts(EquipParam *equip, const char **p1, const void *p2, const void *p3)
{
    if (equip == 0) {
        return;
    }
    int r0 = (int)ChaData_Text2(equip->skill1);
    ((S2 *)p1)->text = r0;
    int r1 = (int)ChaData_Text3(equip->skill1);
    ((S3 *)p2)->text = r1;
    int r2 = (int)ChaData_Text4(equip->skill1);
    ((S4 *)p3)->text = r2;
}

void Equip_FormatEffectText(EquipParam *equipParam, char **number, const char **a, const char **b)
{
    if (equipParam) {
        int maxMp = equipParam->maxMp;
        memset(g_EquipEffectText, 0, 0x100);
        memset(g_EquipEffectDigits, 0, 8);
        memset(g_EquipEffectWideDigits, 0, 8);
        if (Number_CountDigits(maxMp) == 2) {
            sprintf(g_EquipEffectDigits, s_fmt_02d_4, maxMp);
            g_EquipEffectDigits[0] -= '0';
            g_EquipEffectDigits[1] -= '0';
            const short *d0 = &g_FullWidthDigits[g_EquipEffectDigits[0]];
            const short *d1 = &g_FullWidthDigits[g_EquipEffectDigits[1]];
            memmove(g_EquipEffectWideDigits, d0, 2);
            memmove(g_EquipEffectWideDigits + 2, d1, 2);
        } else {
            sprintf(g_EquipEffectDigits, s_fmt_03d, maxMp);
            g_EquipEffectDigits[0] -= '0';
            g_EquipEffectDigits[1] -= '0';
            g_EquipEffectDigits[2] -= '0';
            const short *d0 = &g_FullWidthDigits[g_EquipEffectDigits[0]];
            const short *d1 = &g_FullWidthDigits[g_EquipEffectDigits[1]];
            const short *d2 = &g_FullWidthDigits[g_EquipEffectDigits[2]];
            memmove(g_EquipEffectWideDigits, d0, 2);
            memmove(g_EquipEffectWideDigits + 2, d1, 2);
            memmove(g_EquipEffectWideDigits + 4, d2, 2);
        }
        sprintf(g_EquipEffectText, s_master_mp_up_fmt, g_EquipEffectWideDigits);
        *number = g_EquipEffectText;
        *a = ChaData_Text3(equipParam->skill2);
        *b = ChaData_Text4(equipParam->skill2);
    }
}

int Equip_GetSkillId(EquipParam *equip)
{
    if (!(equip != 0)) {
        return -1;
    }
    return equip->skill1;
}

int Equip_GetSkillData08(EquipParam *equipParam)
{
    int skillId = Equip_GetSkillId(equipParam);
    if (skillId < 0) {
        return 0;
    }
    int r1 = SkillData_Get08(skillId);
    return r1;
}

int Equip_GetBoostedMp(EquipParam *equip, EquipParam *equipParam)
{
    Actor *actor = Actor_FindByKind(ACTOR_KIND_PLAYER);
    int maxMp;
    if (actor == 0)
        return 0;
    maxMp = Chara_GetMaxMp(actor);
    if (equip == 0)
        return maxMp;
    if (equipParam)
        maxMp -= equipParam->maxMp < 0 ? 0 : equipParam->maxMp;
    return maxMp + equip->maxMp;
}

int Equip_GetBoostedMpSlot0(EquipEntry *equipEntry)
{
    return Equip_GetBoostedMp((EquipParam *)equipEntry, (EquipParam *)Equip_GetSlot0());
}

int Equip_GetBoostedMpSlot1(EquipEntry *equipEntry)
{
    return Equip_GetBoostedMp((EquipParam *)equipEntry, (EquipParam *)Equip_GetSlot1());
}

void Equip_GetEffectIcons(EquipParam *equip, int flag, int *a, int *b)
{
    if (!equip)
        return;
    if (flag == 0) {
        int r = -1;
        if (equip->skill1 >= 0)
            r = Skill_GetIcon(equip->skill1);
        *a = r;
        *b = 0x1340048;
    } else if (flag == 1) {
        *a = 0x1340012;
        *b = -1;
    }
}

void Equip_GetSkillIcons(EquipParam *equip, int param_2, unsigned int *param_3, unsigned int *param_4)
{
    if (equip != 0) {
        if (param_2 == 0) {
            if (equip->skill1 < 0) {
                *param_3 = 0x134000e;
                *param_4 = 0xffffffff;
                return;
            }
            *param_3 = 0x134000e;
            *param_4 = 0x134000e;
            return;
        }
        if (param_2 == 1) {
            *param_3 = 0xffffffff;
            *param_4 = 0xffffffff;
        }
    }
}

int Equip_CountOwnedAll(void)
{
    return Equip_CountOwned();
}

int Equip_GetOwned(int p0, const EquipParam **equipParam, int count)
{
    EquipParam *equip = (EquipParam *)equipParam;
    int result = (int)Equip_GetOwnedAt(p0, (int *)count);
    if (result == 0) {
        return 0;
    }
    equip->category = result;
    return 1;
}

int Equip_FindOwned(int group, int id, const EquipParam **entry, int *quantity)
{
    const EquipParam *selected = Equip_Find(group, id);
    if (selected == 0) {
        *entry = selected;
        *quantity = 0;
        return 1;
    }

    const EquipParam *owned = 0;
    int count = 0;
    int length = Equip_CountOwnedAll();
    int index = 0;
    if (index < length) {
        do {
            if (Equip_GetOwned(index, &owned, (int)&count) && selected->category == owned->category &&
                selected->id == owned->id) {
                *entry = owned;
                *quantity = count;
                return 1;
            }
            ++index;
        } while (index < length);
    }

    *entry = selected;
    *quantity = 0;
    return 1;
}

void EquipGlobal_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

bool Equip_SetSlot1(int equip1Category, int equip1Id)
{
    Actor *act;
    if (Equip_IsSlot1Locked())
        return 0;
    g_Save.equip1Category = equip1Category;
    g_Save.equip1Id = equip1Id;
    act = Actor_FindByKind(ACTOR_KIND_PLAYER);
    if (act)
        Master_SetEquip(act, 1, equip1Category, equip1Id, (g_GameState.flags & GAME_DUNGEON) != 0);
    return 1;
}
