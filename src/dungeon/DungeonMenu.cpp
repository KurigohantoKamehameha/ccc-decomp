#include "game/dungeon_menu.h"
#include "game/actor_actions.h"
#include "game/actor_funcs.h"
#include "game/actor_kinds.h"
#include "game/cha_data_funcs.h"
#include "game/chara_funcs.h"
#include "game/dungeon_menu_funcs.h"
#include "game/dungeon_menu_globals.h"
#include "game/field_funcs.h"
#include "game/flag_funcs.h"
#include "game/game_state_funcs.h"
#include "game/gfx_funcs.h"
#include "game/inventory_funcs.h"
#include "game/item_funcs.h"
#include "game/item_param.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_mob_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/master_funcs.h"
#include "game/mem_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/motion_set_funcs.h"
#include "game/number_funcs.h"
#include "game/pad.h"
#include "game/pad_funcs.h"
#include "game/player_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/shop.h"
#include "game/shop_funcs.h"
#include "game/skill_data_funcs.h"
#include "game/skill_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/story_flags.h"
#include "game/task.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/tex_ref.h"
#include "game/text_funcs.h"
#include "game/types.h"
#include "game/var_funcs.h"
#include "game/vec.h"

int DungeonMenu_IsBlockedByFlag3E(int arg0, int arg1)
{
    if ((((arg0 << 0x10) | arg1) == 0x10003) && (Flag_Get(0x3E) != 0)) {
        return 1;
    }
    return 0;
}

int DungeonMenu_IsBlockedByFlag42(int arg0, int arg1)
{
    int r0 = Item_IsInFlag42List(arg0, arg1);
    if (r0 == 0) {
        return 0;
    }
    int r1 = Flag_Get(FLAG_ITEMS_LOCKED);
    if (r1 == 0) {
        return 0;
    }
    return 1;
}

void DungeonMenu_Open(void)
{
    float pos[4];
    DungeonMenu *result;
    DungeonMenu *dungeonMenu;
    pos[0] = 240.0f;
    pos[1] = 136.0f;
    pos[2] = 0;
    LayoutRes_Load("interface/dungeon/i_dun_menu.dat", 0x31, (void *)1);
    Mob_MoveRootParts((Script *)(void *)LayoutRes_Get(0x31, 1), (const Vec3A *)pos);
    Mob_SetFrame((Script *)(void *)LayoutRes_Get(0x31, 1), 25);
    Mob_SetPriority((Script *)(void *)LayoutRes_Get(0x31, 1), 5);
    result = 0;
    dungeonMenu = (DungeonMenu *)Mem_New(sizeof(DungeonMenu));
    if (dungeonMenu) {
        DungeonMenu_Ctor(dungeonMenu);
        result = dungeonMenu;
    }
    g_DungeonMenu = result;
    DungeonMenu_SetupMob(result);
}

struct C : Task {
    int mob;
};

void DungeonMenu_Unload(void)
{
    if (((C *)g_DungeonMenu)) {
        LayoutRes_Unload(0x31);
        Mob_Delete((Mob *)((C *)g_DungeonMenu)->mob);
        delete ((C *)g_DungeonMenu);
        g_DungeonMenu = 0;
    }
}

int DungeonMenu_Show(void)
{
    if (!g_DungeonMenu)
        return 0;
    Task_SetEnabled((Task *)g_DungeonMenu, 1);
    int r = 1;
    g_DungeonMenu->step = 0;
    g_DungeonMenu->helpMode = g_DungeonMenu->tab = r;
    g_DungeonMenu->tabCursor = 0;
    MenuIndicator_Init(&g_DungeonMenu->indicator);
    Layout_SetPriority(&g_DungeonMenu->indicator, 0xB);
    Layout_SetLayer(&g_DungeonMenu->indicator, 1);
    return r;
}

void DungeonMenu_SetArea(int p0, int p1)
{
    if (g_DungeonMenu == 0) {
        return;
    }
    g_DungeonMenu->area = p0;
    g_DungeonMenu->f194 = p1;
}

int DungeonMenu_Ctor(DungeonMenu *dungeonMenu)
{
    int param_1 = (int)dungeonMenu;
    Task_Ctor((Task *)param_1, 0);
    *(unsigned char **)(param_1 + 0x44) = (unsigned char *)&DungeonMenu_vtable;
    Layout_Ctor((Layout *)(param_1 + 0x50));
    ScrollBar_Ctor((ScrollBar *)(param_1 + 0x100));
    *(unsigned int *)(param_1 + 0xb8) = 0;
    *(unsigned int *)(param_1 + 400) = 0xffffffff;
    *(unsigned int *)(param_1 + 0xb0) = 0;
    return param_1;
}

void DungeonMenu_Dtor(DungeonMenu *dungeonMenu, int f)
{
    if (dungeonMenu) {
        dungeonMenu->vtable = DungeonMenu_vtable;
        ScrollBar_Dtor(&dungeonMenu->scrollBar, 2);
        Layout_Dtor(&dungeonMenu->indicator, 2);
        Task_Dtor((Task *)dungeonMenu, 0);
        if (f & 1)
            Mem_Free(dungeonMenu);
    }
}

void DungeonMenu_SetupMob(DungeonMenu *dungeonMenu)
{
    dungeonMenu->mob = Mob_CreateOrFail(1, LayoutRes_Get(0x31, 1), -1, 0, 0);
    *((Mob *)dungeonMenu->mob)->packs = 0x14;
    LayoutMob_SetLayer(((Mob *)dungeonMenu->mob), 1);
    const char *names[9] = {
        "stock", "back", "help_base", "help", "help_icon", "list_base", "list_add", "list_no_00", "mp"};
    int tex[9] = {0x1340044, 0x134000C, 0x134000C, 0x1090001, 0x1340011, 0x1090000, 0x134000C, 0x1340016, 0x1090020};
    for (int i = 0; i < 9; i++) {
        int part = Mob_FindPart((Script *)(((Mob *)dungeonMenu->mob)->layout), names[i]);
        if (part != -1) {
            Mob_SetPartFrame((Script *)(((Mob *)dungeonMenu->mob)->layout), part, tex[i] >> 16);
            Mob_SetPartImage((Script *)(((Mob *)dungeonMenu->mob)->layout), part, 0, tex[i]);
        }
    }
    LayoutMob_ShowPartNamed(((Mob *)dungeonMenu->mob), (int)"mp", 0);
    LayoutMob_ShowPartNamed(((Mob *)dungeonMenu->mob), (int)"stock", 0);
    LayoutMob_ShowPartNamed(((Mob *)dungeonMenu->mob), (int)"list_no_00", 0);
    Task_AddChild(g_RootTask, (Task *)dungeonMenu);
    Task_SetPriority((Task *)dungeonMenu, 7);
    Task_SetEnabled((Task *)dungeonMenu, 0);
}

void DungeonMenu_Close(DungeonMenu *dungeonMenu)
{
    int p0 = (int)dungeonMenu;
    MenuIndicator_Release((Layout *)(p0 + 80));
    ScrollBar_Release((ScrollBar *)(p0 + 256));
    Task_SetEnabled((Task *)p0, 0);
    GameState_Set(0);
}

struct Model;

inline void tint(DungeonMenu *dungeonMenu, LayoutColor c)
{
    for (int i = 0; i < dungeonMenu->indicator.partCount; i++) {
        Layout_SetPartAlpha((Layout *)(Layout *)&dungeonMenu->indicator, i, c);
    }
}

void DungeonMenu_Update(DungeonMenu *card)
{
    DungeonMenu_UpdateOpen((DungeonMenu *)card);
    MenuIndicator_Update((Layout *)(Layout *)&card->indicator);
    int part;
    if ((part = Mob_FindPart(card->mob->layout, "csr")) != -1) {
        int row = 0;
        switch (card->tab) {
        case 1:
            row = card->itemCursor;
            break;
        case 2:
            row = card->skillCursor;
            break;
        }
        LayoutColor color = Mob_GetPartColor(card->mob->layout, part);
        tint(card, color);
        Vec2A pos, at;
        Mob_GetPartPos(card->mob->layout, part, &pos);
        at.x = pos.x;
        at.y = pos.y + 21 * row;
        card->indicator.pos = at;
    }
    Mob_Update(card->mob);
    Mob_UpdateParts((MobLayout *)card->mob->layout, 0, 0, 0);
    ScrollBar_Update((ScrollBar *)&card->scrollBar);
    part = Mob_FindPart(card->mob->layout, "list_base");
    if (part != -1) {
        Vec2A pos, at;
        LayoutColor labelColor = Mob_GetPartColor(card->mob->layout, part);
        Mob_GetPartPos(card->mob->layout, part, &pos);
        ScrollBar_SetAlpha((ScrollBar *)&card->scrollBar, labelColor.rgba[3]);
        at.x = pos.x + 353.0f;
        at.y = pos.y + 1.0f;
        ScrollBar_SetPos((ScrollBar *)&card->scrollBar, &at);
    }
}

void DungeonMenu_Draw(DungeonMenu *dungeonMenu)
{
    int m;
    Mob_Draw(((Mob *)dungeonMenu->mob)->layout, 0.0f, 0.0f, 0);
    m = dungeonMenu->tab;
    if (m < 2) {
        if (m > 0)
            DungeonMenu_DrawItemList(dungeonMenu);
    } else if (m < 3) {
        DungeonMenu_DrawSkillList(dungeonMenu);
    }
    MenuIndicator_Draw(&dungeonMenu->indicator);
    DungeonMenu_DrawHelp(dungeonMenu);
}

void DungeonMenu_DrawHelp(DungeonMenu *shop)
{
    int part = Mob_FindPart(((Mob *)shop->mob)->layout, "help_font");
    if (part == -1)
        return;
    switch (shop->helpMode) {
    case 1: {
        ItemParam *item = (ItemParam *)Item_GetOwnedInCategory(shop->itemRow, 1, 0);
        if (!item)
            return;
        DungeonMenu_DrawTextAtPart(shop, ((Mob *)shop->mob), 0.0f, 0.0f, -1, part, item->help, -1, 0);
        break;
    }
    case 2: {
        int id = Master_GetEquipSkill(Actor_FindByKind(ACTOR_KIND_PLAYER), shop->skillRow, 1);
        DungeonMenu_DrawTextAtPart(shop, ((Mob *)shop->mob), 0.0f, 0.0f, -1, part, ChaData_Text4(id), -1, 0);
        break;
    }
    }
}

void DungeonMenu_ScrollList(DungeonMenu *screen, int index)
{
    int part = Mob_FindPart((Script *)(((Mob *)screen->mob)->layout), "list_add");
    if (part != -1) {
        Vec4 position;
        position.x = 0.0f;
        position.y = (float)(21 * index);
        position.z = 0.0f;
        Mob_SetPartOffset((Script *)(((Mob *)screen->mob)->layout), part, &position);
    }
}

struct Entry {
    char pad0[0x10];
    int layer;
    char pad14[0x24];
    float x;
    char pad3C[0x1C];
    float y;
    char pad5C[0x12B];
    unsigned char alpha;
    char pad188[0x58];
};

struct Table {
    char pad0[0x88];
    Entry *entries;
};

struct Owner {
    int f0;
    Table *table;
};

void DungeonMenu_DrawTextAtPart(
    DungeonMenu *dungeonMenu, Mob *mob, float x, float y, int a, int index, const char *text, int rgb, int align)
{
    void *self = (void *)dungeonMenu;
    Owner *owner = (Owner *)mob;
    Entry *entry = &owner->table->entries[index];
    Text_Draw(x + entry->x, y + (entry->y + 8.0f), 1.0f, 1.0f, a, -1, text, align,
        entry->alpha << 24 | ((rgb >> 16) & 0xFF) << 16 | ((rgb >> 8) & 0xFF) << 8 | (rgb & 0xFF), 0, 0x200000, 1,
        entry->layer, 0, 0);
}

int DungeonMenu_CanUseItem(DungeonMenu *dungeonMenu)
{
    ItemParam *r0 = (ItemParam *)Item_GetOwnedInCategory(dungeonMenu->itemRow, 0x1, 0);
    if (r0 == 0) {
        return 0;
    }
    int r1 = DungeonMenu_IsItemBlocked(dungeonMenu, r0->category, r0->id);
    if (r1 != 0) {
        return 0;
    }
    int r2 = DungeonMenu_CanApplyEffect(dungeonMenu, r0->effectOp, r0->target);
    return r2;
}

int DungeonMenu_CanUseSkill(DungeonMenu *dungeonMenu, int id)
{
    void *actor = Actor_FindByKind(ACTOR_KIND_PLAYER);
    int selected = dungeonMenu->skillRow;
    void *skill;
    int first, second;
    if (id >= 0)
        selected = id;
    int one = 1;
    skill = (void *)Master_GetEquipSkill((Actor *)actor, selected, 1);
    if (DungeonMenu_IsSkillBlocked(dungeonMenu, (int)skill) == one)
        return 0;
    first = SkillData_Get0E((int)skill);
    second = SkillData_Get0C((int)skill);
    return DungeonMenu_CanApplyEffect(dungeonMenu, first, second);
}

int DungeonMenu_IsSkillBlocked(DungeonMenu *dungeonMenu, int a)
{
    return Skill_IsBlocked(a);
}

int DungeonMenu_IsItemBlocked(DungeonMenu *dungeonMenu, int a, int b)
{
    if (DungeonMenu_IsBlockedByFlag3E(a, b))
        return 1;
    if (DungeonMenu_IsBlockedByFlag42(a, b))
        return 1;
    return 0;
}

inline bool Hit(int i)
{
    return g_Pad.btn[i].pressed == PAD_PRESSED;
}

inline void Play_(int id, bool c)
{
    Sound_PlaySeIndex(g_Sound, id, c, 0, 0x7F, 0x40);
}

inline void Play(int id)
{
    Play_(id, false);
}

inline int Min(int a, int b)
{
    if (a < b)
        return a;
    return b;
}

void DungeonMenu_UpdateOpen(DungeonMenu *dungeonMenu)
{
    int n;
    switch (dungeonMenu->step) {
    case 0:
        Play(0x21);
        Mob_Play(((Mob *)g_DungeonMenu->mob), -1, 7, 0);
        dungeonMenu->step = 1;
        dungeonMenu->skillRow = dungeonMenu->tabCursor = 0;
        dungeonMenu->skillCursor = 0;
        dungeonMenu->skillCount = Player_GetSkillCount();
        dungeonMenu->visibleSkills = 6;
        dungeonMenu->visibleSkills = Min(dungeonMenu->skillCount, 6);
        dungeonMenu->itemCursor = dungeonMenu->itemRow = 0;
        dungeonMenu->itemCount = Item_CountOwnedInCategory(1);
        dungeonMenu->visibleItems = 6;
        n = dungeonMenu->itemCount;
        dungeonMenu->visibleItems = Min(n, 6);
        float w = 126.0f, h = n * 21;
        ScrollBar_Setup(&dungeonMenu->scrollBar, w, h, n, 0xFF92C928, 0xFF293E00);
        ScrollBar_SetLayer(&dungeonMenu->scrollBar, 1);
        ScrollBar_SetPriority(&dungeonMenu->scrollBar, 5);
        ScrollBar_SetAdditive(&dungeonMenu->scrollBar);
        Shop_UpdateTabAndHelpIcons((Shop *)dungeonMenu);
        DungeonMenu_ScrollList(dungeonMenu, 0);
        dungeonMenu->listStep = 10;
        break;
    case 1:
        if (((Mob *)dungeonMenu->mob)->flags & 2)
            dungeonMenu->step = 10;
        break;
    case 10:
        n = 0;
        if (dungeonMenu->listStep == 10) {
            if (Hit(10)) {
                Play(5);
                Mob_Play(((Mob *)dungeonMenu->mob), -1, 8, 0);
                dungeonMenu->step = 20;
            } else if (Hit(5) || Hit(6)) {
                if (--dungeonMenu->tabCursor <= -1)
                    dungeonMenu->tabCursor = 1;
                n = 1;
            } else if (Hit(3) || Hit(7)) {
                if (++dungeonMenu->tabCursor > 1) {
                    dungeonMenu->tabCursor = 0;
                }
                n = 1;
            }
            if (n) {
                switch (dungeonMenu->tabCursor) {
                case 0:
                    dungeonMenu->helpMode = dungeonMenu->tab = 1;
                    DungeonMenu_ScrollList(dungeonMenu, dungeonMenu->itemCursor);
                    break;
                case 1:
                    dungeonMenu->tab = 2;
                    dungeonMenu->helpMode = 2;
                    DungeonMenu_ScrollList(dungeonMenu, dungeonMenu->skillCursor);
                    break;
                }
                Shop_UpdateTabAndHelpIcons((Shop *)dungeonMenu);
                Play(15);
            }
        }
        switch (dungeonMenu->tab) {
        case 1:
            DungeonMenu_UpdateItemList(dungeonMenu);
            break;
        case 2:
            DungeonMenu_UpdateSkillList(dungeonMenu);
            break;
        }
        break;
    case 20:
        if (((Mob *)dungeonMenu->mob)->flags & 2)
            DungeonMenu_Close(dungeonMenu);
        break;
    }
}

struct Item {
    int a, b;
};

inline bool Held(int i)
{
    return g_Pad.btn[i].pressed == PAD_PRESSED || g_Pad.btn[i].pressed == PAD_HELD;
}

inline void Play(int id, bool ch)
{
    Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40);
}

inline void Blink(DungeonMenu *dungeonMenu, int dir)
{
    if (dir < 0) {
        if (dungeonMenu->itemRow == dungeonMenu->itemCount - 1)
            ScrollBar_ToEnd(&dungeonMenu->scrollBar);
        else
            ScrollBar_ScrollUp(&dungeonMenu->scrollBar, 1);
    } else {
        if (dungeonMenu->itemRow == 0)
            ScrollBar_ToTop(&dungeonMenu->scrollBar);
        else
            ScrollBar_ScrollDown(&dungeonMenu->scrollBar, 1);
    }
}

void DungeonMenu_UpdateItemList(DungeonMenu *dungeonMenu)
{
    switch (dungeonMenu->listStep) {
    case 10:
        if (dungeonMenu->itemCount) {
            int dir = 0;
            int old = dungeonMenu->itemRow;
            if (!Held(2) && !Held(4))
                dungeonMenu->scrollFlags &= ~1;
            if (Hit(9)) {
                if (!DungeonMenu_CanUseItem(dungeonMenu)) {
                    Play(7, true);
                } else {
                    Play(3, false);
                    dungeonMenu->listStep = 30;
                }
            } else if (Pad_IsFastRepeat((PadRepeat *)&g_Pad, 2)) {
                int fl = dungeonMenu->scrollFlags;
                dungeonMenu->itemRow--;
                int nf = 1 | fl;
                if (dungeonMenu->itemRow <= -1) {
                    if (fl & 1) {
                        dungeonMenu->itemRow = 0;
                        dungeonMenu->itemCursor = 0;
                    } else {
                        dungeonMenu->itemRow = dungeonMenu->itemCount - 1;
                        dungeonMenu->itemCursor = dungeonMenu->visibleItems - 1;
                    }
                } else {
                    dungeonMenu->itemCursor--;
                    if (dungeonMenu->itemRow <= 0) {
                        dungeonMenu->itemRow = 0;
                        dungeonMenu->itemCursor = 0;
                    } else {
                        dungeonMenu->itemCursor = dungeonMenu->itemCursor < 1 ? 1 : dungeonMenu->itemCursor;
                    }
                }
                dungeonMenu->scrollFlags = nf;
                dir = -1;
            } else if (Pad_IsFastRepeat((PadRepeat *)&g_Pad, 4)) {
                dungeonMenu->itemRow++;
                bool ov = dungeonMenu->itemRow >= dungeonMenu->itemCount;
                int nf = dungeonMenu->scrollFlags | 1;
                if (dungeonMenu->itemRow >= dungeonMenu->itemCount) {
                    if (dungeonMenu->scrollFlags & 1) {
                        dungeonMenu->itemRow = dungeonMenu->itemCount - 1;
                        dungeonMenu->itemCursor = dungeonMenu->visibleItems - 1;
                    } else {
                        dungeonMenu->itemRow = 0;
                        dungeonMenu->itemCursor = 0;
                    }
                } else {
                    dungeonMenu->itemCursor++;
                    if (dungeonMenu->itemRow >= dungeonMenu->itemCount - 1) {
                        dungeonMenu->itemRow = dungeonMenu->itemCount - 1;
                        dungeonMenu->itemCursor = dungeonMenu->visibleItems - 1;
                    } else if (dungeonMenu->itemCursor >= dungeonMenu->visibleItems - 1) {
                        dungeonMenu->itemCursor = dungeonMenu->visibleItems - 2;
                    }
                }
                dungeonMenu->scrollFlags = nf;
                dir = 1;
            }
            if (dir && old != dungeonMenu->itemRow) {
                Blink(dungeonMenu, dir);
                Play(2, true);
                DungeonMenu_ScrollList(dungeonMenu, dungeonMenu->itemCursor);
            }
        } else if (Hit(9)) {
            Play(7, true);
        }
        break;
    case 30:
        dungeonMenu->listStep = 31;
        break;
    case 31:
        if (*((int *)dungeonMenu->mob) & 2) {
            Item *item = (Item *)Item_GetOwnedInCategory(dungeonMenu->itemRow, 1, 0);
            int ok = 1;
            if (item) {
                Actor *actor = Actor_FindByKind(ACTOR_KIND_PLAYER);
                if (actor) {
                    actor->usedItemCategory = item->a;
                    actor->usedItemId = item->b;
                    int v = (int)(0.5f * MotionSet_GetLength(actor->motionSet, -1, 0x5DC));
                    Actor_SetAction(actor, ACTION_USE_ITEM, 1);
                    if (v == 0)
                        v = 45;
                    ActorMgr_RequestHidden(actor, v, 1);
                }
                if (((item->a << 16) | item->b) == 0x10003 && (Field_GetFlags() & 0x100000))
                    ok = 0;
                if (ok == 1) {
                    Inventory_Add(item->a, item->b, -1);
                    Var_CountItemUse(1);
                }
            }
            DungeonMenu_Close(dungeonMenu);
        }
        break;
    }
}

inline int Max0(int v)
{
    int r = 0;
    if (v >= 0)
        r = v;
    return r;
}

inline void Set(Actor *actor, void *sk)
{
    actor->usedSkill = (int)sk;
    if (actor->partner)
        actor->partner->usedSkill = (int)sk;
}

inline void SetC(Actor *actor, int c, void *sk)
{
    actor->skillCost = c;
    actor->usedSkill = (int)sk;
    if (actor->partner)
        actor->partner->usedSkill = (int)sk;
}

void DungeonMenu_UpdateSkillList(DungeonMenu *dungeonMenu)
{
    switch (dungeonMenu->listStep) {
    case 10: {
        int count = dungeonMenu->skillCount;
        int ok = Hit(9);
        if (count) {
            int moved = 0;
            int prev = dungeonMenu->skillRow;
            if (ok) {
                if (DungeonMenu_CanUseSkill(dungeonMenu, -1)) {
                    Actor *actor = Actor_FindByKind(ACTOR_KIND_PLAYER);
                    int cost = Skill_GetMpCost(Master_GetEquipSkill(actor, dungeonMenu->skillRow, 1), actor, 0);
                    int have = Chara_GetMp(actor);
                    if (have < cost) {
                        Play(7, true);
                        break;
                    }
                    Play(3, false);
                    dungeonMenu->listStep = 30;
                } else {
                    Play(7, true);
                }
            } else if (Hit(2)) {
                if (--dungeonMenu->skillRow < 0) {
                    dungeonMenu->skillRow = count - 1;
                    dungeonMenu->skillCursor = dungeonMenu->visibleSkills - 1;
                } else {
                    dungeonMenu->skillCursor = Max0(--dungeonMenu->skillCursor);
                }
                moved = 1;
            } else if (Hit(4)) {
                if (++dungeonMenu->skillRow >= count) {
                    dungeonMenu->skillRow = 0;
                    dungeonMenu->skillCursor = 0;
                } else {
                    if (++dungeonMenu->skillCursor >= dungeonMenu->visibleSkills)
                        dungeonMenu->skillCursor = dungeonMenu->visibleSkills - 1;
                }
                moved = 1;
            }
            if (moved && prev != dungeonMenu->skillRow) {
                Play(2, true);
                DungeonMenu_ScrollList(dungeonMenu, dungeonMenu->skillCursor);
            }
        } else if (ok) {
            Play(7, true);
        }
        break;
    }
    case 30:
        dungeonMenu->listStep = 31;
        break;
    case 31:
        if (((Mob *)dungeonMenu->mob)->flags & 2) {
            Actor *actor = Actor_FindByKind(ACTOR_KIND_PLAYER);
            void *sk = (void *)Master_GetEquipSkill(actor, dungeonMenu->skillRow, 1);
            int cost = Skill_GetMpCost((int)sk, actor, 0);
            if (!(Chara_GetMp(actor) < cost) && actor) {
                Chara_AddMp(actor, -cost);
                actor->usedSkill = (int)sk;
                actor->skillCost = cost;
                if (actor->partner)
                    actor->partner->usedSkill = (int)sk;
                void *eff = actor->motionSet;
                int n = (int)(MotionSet_GetLength((MotionSet *)eff, -1, SkillData_Get18((int)sk)) * 0.5f);
                if (n == 0)
                    n = 45;
                Actor_SetAction(actor, ACTION_USE_SKILL, 1);
                ActorMgr_RequestHidden(actor, n, 1);
            }
            DungeonMenu_Close(dungeonMenu);
        }
        break;
    }
}

struct DrawItemListItem {
    int a, b;
    char name[4];
};

void DungeonMenu_DrawItemList(DungeonMenu *dungeonMenu)
{
    LayoutColor c, c2;
    int n;
    Vec2A t, p, q;
    int part;
    int first = dungeonMenu->itemRow - dungeonMenu->itemCursor;
    if (dungeonMenu->itemCount != 0) {
        part = Mob_FindPart((((Mob *)dungeonMenu->mob)->layout), "list_no_00");
        if (part == -1)
            return;
        c = Mob_GetPartColor(((Mob *)dungeonMenu->mob)->layout, part);
        Mob_GetPartPos(((Mob *)dungeonMenu->mob)->layout, part, &t);
        p.x = t.x + 8.0f;
        p.y = t.y - 2.0f;
        part = Mob_FindPart(((Mob *)dungeonMenu->mob)->layout, "icon");
        if (part == -1)
            return;
        c2 = Mob_GetPartColor(((Mob *)dungeonMenu->mob)->layout, part);
        Mob_GetPartPos(((Mob *)dungeonMenu->mob)->layout, part, &t);
        q.x = t.x;
        q.y = t.y;
        int layer = Mob_GetPartPriority(((Mob *)dungeonMenu->mob)->layout, part);
        TexRef *img1 = TexBank_GetImage(0x1340006);
        TexRef *img2 = TexBank_GetImage(0x1340044);
        part = Mob_FindPart(((Mob *)dungeonMenu->mob)->layout, "list_font");
        if (part != -1) {
            int normal = (c.rgba[3] << 24) | 0xF0F0F0;
            int sel = (c.rgba[3] << 24) | 0x48300D;
            int dis = (c.rgba[3] << 24) | 0x808080;
            for (int i = 0; i < 6; i++) {
                DrawItemListItem *item = (DrawItemListItem *)Item_GetOwnedInCategory(first + i, 1, &n);
                if (item) {
                    int col = normal;
                    float dy = (float)(21 * i);
                    if (i == dungeonMenu->itemCursor)
                        col = sel;
                    if (DungeonMenu_IsItemBlocked(dungeonMenu, item->a, item->b))
                        col = dis;
                    DungeonMenu_DrawTextAtPart(
                        dungeonMenu, ((Mob *)dungeonMenu->mob), 0.0f, dy, 15, part, item->name, col, 0);
                    Number_Draw(&p, n, 1, 1, col, 1, 15);
                    if (img1) {
                        float sx = 1.0f, sy = 1.0f, r = 0.0f;
                        float px = q.x + (float)img1->halfWidth;
                        float py = q.y + (float)img1->halfHeight + dy;
                        Gfx_DrawSprite(px, py, sx, sy, r, c2.word, 0, 0, 0x1340006, 1, layer);
                    }
                    if (img2)
                        Gfx_DrawSprite(q.x - 240.0f + 136.0f + 240.0f + 123.0f + (float)img2->halfWidth,
                            q.y - 136.0f + 38.0f + 136.0f + -35.0f + 2.0f + (float)img2->halfHeight + dy, 1.0f, 1.0f,
                            0.0f, col, 0, 0, 0x1340044, 1, layer);
                    p.y += 21.0f;
                }
            }
        }
    } else {
        part = Mob_FindPart((((Mob *)dungeonMenu->mob)->layout), "list_font");
        if (part != -1)
            DungeonMenu_DrawTextAtPart(
                dungeonMenu, ((Mob *)dungeonMenu->mob), 0.0f, 0.0f, 15, part, "-NO DATA-", 0xFFF0F0F0, 16);
    }
    if (dungeonMenu->itemCount)
        ScrollBar_Draw(&dungeonMenu->scrollBar);
}

int DungeonMenu_CanApplyEffect(DungeonMenu *context, int mode, int target)
{
    int missing = 0;
    Actor *actors[2] = {0, 0};
    Actor *first = Actor_FindByKind(ACTOR_KIND_PLAYER);
    int res = 1;
    Actor *second = Actor_FindByKind(ACTOR_KIND_SERVANT);
    int i, stop = 0;
    switch (mode) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 7:
    case 8:
        switch (target) {
        case 0:
            actors[0] = first;
            break;
        case 2:
            actors[0] = first;
            actors[1] = second;
            break;
        case 1:
            actors[0] = second;
            break;
        }
        break;
    case 6:
        return res;
    default:
        return res;
    }

    for (i = 0; i < 2; i++) {
        if (!actors[i])
            continue;
        switch (mode) {
        case 0:
        case 1:
        case 7:
            if (Chara_GetHp(actors[i]) < Chara_GetMaxHp(actors[i]))
                missing++;
            break;
        case 2:
        case 3:
            if (Chara_GetMp(actors[i]) < Chara_GetMaxMp(actors[i]))
                missing++;
            break;
        case 4:
        case 5:
        case 8:
            if (Chara_GetHp(actors[i]) < Chara_GetMaxHp(actors[i]))
                missing++;
            if (Chara_GetMp(actors[i]) < Chara_GetMaxMp(actors[i]))
                missing++;
            break;
        }
    }
    if (missing) {
        return res;
    }
    return 0;
end:
    return res;
}

void DungeonMenu_DrawSkillList(DungeonMenu *dungeonMenu)
{
    LayoutColor c;
    Vec2A t, p, q;
    int part, text;
    void *act = Actor_FindByKind(ACTOR_KIND_PLAYER);
    int first = dungeonMenu->skillRow - dungeonMenu->skillCursor;
    if (dungeonMenu->skillCount != 0) {
        int n = dungeonMenu->skillCount < 7 ? dungeonMenu->skillCount : 7;
        part = Mob_FindPart(((Mob *)dungeonMenu->mob)->layout, "list_no_00");
        if (part == -1)
            return;
        text = Mob_FindPart(((Mob *)dungeonMenu->mob)->layout, "icon");
        if (text == -1)
            return;
        c = Mob_GetPartColor(((Mob *)dungeonMenu->mob)->layout, text);
        Mob_GetPartPos(((Mob *)dungeonMenu->mob)->layout, text, &t);
        q.x = t.x;
        q.y = t.y;
        int layer = Mob_GetPartPriority(((Mob *)dungeonMenu->mob)->layout, text);
        text = Mob_FindPart(((Mob *)dungeonMenu->mob)->layout, "list_font");
        if (text == -1)
            return;
        Mob_GetPartPos(((Mob *)dungeonMenu->mob)->layout, part, &t);
        p.x = t.x + 8.0f;
        p.y = t.y - 2.0f;
        Vec2A off;
        off.x = 0.0f;
        off.y = 0.0f;
        LayoutMob_GetPartPosNamed(((Mob *)dungeonMenu->mob), (int)"mp", (Vec4 *)&off);
        for (int i = 0; i < n; i++) {
            int col, col2;
            int idx = first + i;
            int id = Master_GetEquipSkill((Actor *)act, idx, 1);
            int cost = Skill_GetMpCost(id, (Actor *)act, 0);
            int dy = 21 * i;
            if (!DungeonMenu_CanUseSkill(dungeonMenu, idx)) {
                col = (c.rgba[3] << 24) | 0x808080;
                col2 = col;
            } else if (Chara_GetMp((Actor *)act) < cost) {
                col = (c.rgba[3] << 24) | 0x808080;
                col2 = col;
            } else {
                col = (c.rgba[3] << 24) | 0xF0F0F0;
                col2 = c.word;
                if (i == dungeonMenu->skillCursor)
                    col = (c.rgba[3] << 24) | 0x48300D;
            }
            DungeonMenu_DrawTextAtPart(
                dungeonMenu, ((Mob *)dungeonMenu->mob), 0.0f, dy, 15, text, ChaData_Text0(id), col, 16);
            Number_Draw(&p, cost, 1, 1, col, 1, 15);
            int res = 0x1090020;
            TexRef *img = TexBank_GetImage(res);
            if (img) {
                float x = off.x + (float)img->halfWidth;
                float y = off.y + (float)img->halfHeight + dy;
                Gfx_DrawSprite(x, y, 1.0f, 1.0f, 0.0f, col, 0, 0, res, 1, layer);
            }
            res = Skill_GetIcon(id);
            img = TexBank_GetImage(res);
            if (img) {
                float x = q.x + (float)img->halfWidth;
                float y = q.y + (float)img->halfHeight + dy;
                Gfx_DrawSprite(x, y, 1.0f, 1.0f, 0.0f, col2, 0, 0, res, 1, layer);
            }
            p.y += 21.0f;
        }
    } else {
        int e = Mob_FindPart(((Mob *)dungeonMenu->mob)->layout, "list_font");
        if (e != -1)
            DungeonMenu_DrawTextAtPart(
                dungeonMenu, ((Mob *)dungeonMenu->mob), 0.0f, 0.0f, 15, e, "-NO DATA-", 0xFFF0F0F0, 16);
    }
}
