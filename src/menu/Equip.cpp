#include "game/ref.h"
#include "game/addr.h"
#include "game/by_language.h"
#include "game/unsized.h"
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
extern REF(short) g_FullWidthDigits;
extern const char s_master_mp_up_fmt[UNSIZED], s_interface_equip_msg_bin[UNSIZED],
    s_interface_equip_equip_all_00_dat[UNSIZED], s_interface_equip_0000_mob[UNSIZED],
    s_interface_equip_equip_00_txb[UNSIZED], s_fmt_02d_4[UNSIZED], s_fmt_03d[UNSIZED];
extern char s_pack_equip[], s_pack_equip_pak[];
extern const ScreenStateFunc Equip_Unload_method, EquipMenu_UpdateMain_method, EquipMenu_ReleasePack_method;
}

EquipParam *Equip_Find(int category, int id)
{
    for (int i = 0; i < g_EquipTable->count; i++) {
        if (g_EquipTable->items[i].category == category && g_EquipTable->items[i].id == id)
            return &g_EquipTable->items[i];
    }
    return 0;
}

EquipParam *Equip_GetByIndex(unsigned int index)
{
    unsigned int position = 0;
    int i;
    for (i = 0; i < g_EquipTable->count; i++) {
        if (position == index)
            return &g_EquipTable->items[i];
        position++;
    }
    return 0;
}

int Equip_CountOwned(void)
{
    int first = Item_Count();
    int end = first + g_EquipTable->count;
    int owned = 0;
    int i;
    for (i = first; i < end; i++) {
        if (g_Save.inv[i].count && Equip_GetByIndex(i - first))
            owned++;
    }
    return owned;
}

void *Equip_GetOwnedAt(int index, int *count)
{
    int first = Item_Count();
    int end = first + g_EquipTable->count;
    int i, found = 0;
    for (i = first; i < end; i++) {
        if (g_Save.inv[i].count) {
            void *equip = Equip_GetByIndex(i - first);
            if (equip) {
                if (found == index) {
                    if (count)
                        *count = g_Save.inv[i].count;
                    return equip;
                }
                found++;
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
    Pak_ReleaseByName((Addr)(&s_pack_equip_pak));
    Pak_Release((Addr)(&s_pack_equip_pak));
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
        if (!FileRef_Load((Addr)s_interface_equip_msg_bin, (FileRef *)&g_EquipText.data, (Addr)&g_EquipText.size)) {
            Task_SetState(&menu->state, Equip_Unload_method, 0);
        }
        Task_SetPhase(&menu->state, 1);
        break;
    }
    case 1: {
        FileRef_Set((PopupDialog *)((AssetBuffer *)&menu->text), (Addr)g_EquipText.data, g_EquipText.size);
        Task_SetState(&menu->state, EquipMenu_UpdateMain_method, 0);
        break;
    }
    }
}

void Equip_Unload(EquipMenu *menu)
{
    MenuIndicator_Release(&menu->indicator);
    Layout_Release((Layout *)(void *)(((Addr)&menu->layout)));
    FileRef_Free((FileRef *)&g_EquipText);
    TexBank_Free(0x132);
    ResTable_Remove(0x413);
    LayoutRes_Unload(0x413);
    Task_SetState(&menu->state, EquipMenu_ReleasePack_method, 0);
}

int Equip_CountOwnedValid(void)
{
    int valid = 0;
    int count = Equip_CountOwned();
    for (int i = 0; i < count; i++) {
        if (Equip_GetOwnedAt(i, 0))
            valid++;
    }
    return valid;
}

int Equip_ListOwned(EquipEntry *out, int max, int skip)
{
    if (!(out) || max <= 0)
        return 0;
    int listed = 0;
    int count = Equip_CountOwned();
    for (int i = 0; i < count; i++) {
        EquipParam *equip = (EquipParam *)Equip_GetOwnedAt(i, 0);
        if (!equip)
            continue;
        if (--skip >= 0)
            continue;
        out[listed].param = *equip;
        out[listed].count = Equip_GetOwnedCount(equip);
        if (++listed >= max)
            break;
    }
    return listed;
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
    int result = Equip_SetSlot0(equip->category, equip->id);
    return result;
}

int Equip_TrySetSlot1(EquipParam *equip)
{
    int isNotEquipped = Equip_IsNotEquipped((EquipEntry *)equip);
    if (isNotEquipped == 0) {
        return 0;
    }
    int result = Equip_SetSlot1(equip->category, equip->id);
    return result;
}

int Equip_SetSlot0(int equip0Category, int equip0Id)
{
    void *player;
    if (Equip_IsSlot0Locked())
        return 0;
    g_Save.equip0Category = equip0Category;
    g_Save.equip0Id = equip0Id;
    player = Actor_FindByKind(ACTOR_KIND_PLAYER);
    if (player)
        Master_SetEquip((Actor *)player, 0, equip0Category, equip0Id, (g_GameState.flags & GAME_DUNGEON) != 0);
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

Addr Equip_GetSlot0(void)
{
    Addr result = (Addr)Equip_Find(g_Save.equip0Category, g_Save.equip0Id);
    return result;
}

Addr Equip_GetSlot1(void)
{
    Addr result = (Addr)Equip_Find(g_Save.equip1Category, g_Save.equip1Id);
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
    Addr slot0 = Equip_GetSlot0();
    Addr slot1 = Equip_GetSlot1();
    int isInSlot0 = Equip_IsSame((EquipParam *)slot0, (int *)equipEntry);
    if (isInSlot0 != 0) {
        return 0;
    }
    int isInSlot1 = Equip_IsSame((EquipParam *)slot1, (int *)equipEntry);
    if (isInSlot1 != 0) {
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

Addr Equip_GetSkillName(EquipParam *equip)
{
    if (equip == 0) {
        return 0;
    }
    Addr result = (Addr)ChaData_Text0(equip->skill1);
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

void Equip_GetSkillTexts(EquipParam *equip, const char **name, const void *line1, const void *line2)
{
    if (equip == 0) {
        return;
    }
    Addr nameText = (Addr)ChaData_Text2(equip->skill1);
    ((S2 *)name)->text = nameText;
    Addr text1 = (Addr)ChaData_Text3(equip->skill1);
    ((S3 *)line1)->text = text1;
    Addr text2 = (Addr)ChaData_Text4(equip->skill1);
    ((S4 *)line2)->text = text2;
}

// Digits have the full width of a Japanese letter.
#define DIGIT_BYTES BY_LANGUAGE(2, 1)

void Equip_FormatEffectText(EquipParam *equipParam, char **number, const char **line1, const char **line2)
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
            const short *digit0 = &g_FullWidthDigits[g_EquipEffectDigits[0]];
            const short *digit1 = &g_FullWidthDigits[g_EquipEffectDigits[1]];
            memmove(g_EquipEffectWideDigits, digit0, DIGIT_BYTES);
            memmove(g_EquipEffectWideDigits + DIGIT_BYTES, digit1, DIGIT_BYTES);
        } else {
            sprintf(g_EquipEffectDigits, s_fmt_03d, maxMp);
            g_EquipEffectDigits[0] -= '0';
            g_EquipEffectDigits[1] -= '0';
            g_EquipEffectDigits[2] -= '0';
            const short *digit0 = &g_FullWidthDigits[g_EquipEffectDigits[0]];
            const short *digit1 = &g_FullWidthDigits[g_EquipEffectDigits[1]];
            const short *digit2 = &g_FullWidthDigits[g_EquipEffectDigits[2]];
            memmove(g_EquipEffectWideDigits, digit0, DIGIT_BYTES);
            memmove(g_EquipEffectWideDigits + DIGIT_BYTES, digit1, DIGIT_BYTES);
            memmove(g_EquipEffectWideDigits + 2 * DIGIT_BYTES, digit2, DIGIT_BYTES);
        }
        sprintf(
            g_EquipEffectText, BY_LANGUAGE(s_master_mp_up_fmt, English_GetText(0x08A29B70)), g_EquipEffectWideDigits);
        *number = g_EquipEffectText;
        *line1 = ChaData_Text3(equipParam->skill2);
        *line2 = ChaData_Text4(equipParam->skill2);
    }
}

int Equip_GetSkillId(EquipParam *equip)
{
    if (!(equip != 0)) {
        return -1;
    }
    return equip->skill1;
}

Addr Equip_GetSkillData08(EquipParam *equipParam)
{
    int skillId = Equip_GetSkillId(equipParam);
    if (skillId < 0) {
        return 0;
    }
    int result = SkillData_Get08(skillId);
    return result;
}

int Equip_GetBoostedMp(EquipParam *equip, EquipParam *replaced)
{
    Actor *actor = Actor_FindByKind(ACTOR_KIND_PLAYER);
    int maxMp;
    if (actor == 0)
        return 0;
    maxMp = Chara_GetMaxMp(actor);
    if (equip == 0)
        return maxMp;
    if (replaced)
        maxMp -= replaced->maxMp < 0 ? 0 : replaced->maxMp;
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

void Equip_GetEffectIcons(EquipParam *equip, int kind, int *first, int *second)
{
    if (!equip)
        return;
    if (kind == 0) {
        int icon = -1;
        if (equip->skill1 >= 0)
            icon = Skill_GetIcon(equip->skill1);
        *first = icon;
        *second = 0x1340048;
    } else if (kind == 1) {
        *first = 0x1340012;
        *second = -1;
    }
}

void Equip_GetSkillIcons(EquipParam *equip, int tab, unsigned int *icon1, unsigned int *icon2)
{
    if (equip != 0) {
        if (tab == 0) {
            if (equip->skill1 < 0) {
                *icon1 = 0x134000e;
                *icon2 = 0xffffffff;
                return;
            }
            *icon1 = 0x134000e;
            *icon2 = 0x134000e;
            return;
        }
        if (tab == 1) {
            *icon1 = 0xffffffff;
            *icon2 = 0xffffffff;
        }
    }
}

int Equip_CountOwnedAll(void)
{
    return Equip_CountOwned();
}

int Equip_GetOwned(int index, const EquipParam **equipParam, Addr count)
{
    EquipParam *equip = (EquipParam *)equipParam;
    Addr result = (Addr)Equip_GetOwnedAt(index, (int *)count);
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
            if (Equip_GetOwned(index, &owned, (Addr)&count) && selected->category == owned->category &&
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
    Actor *player;
    if (Equip_IsSlot1Locked())
        return 0;
    g_Save.equip1Category = equip1Category;
    g_Save.equip1Id = equip1Id;
    player = Actor_FindByKind(ACTOR_KIND_PLAYER);
    if (player)
        Master_SetEquip(player, 1, equip1Category, equip1Id, (g_GameState.flags & GAME_DUNGEON) != 0);
    return 1;
}
