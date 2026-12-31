#include "game/ref.h"
#include "game/addr.h"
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
#ifdef CCC_PORT
#include "menu_pointer.h"
#endif

int DungeonMenu_IsBlockedByFlag3E(int category, int id)
{
    if ((category << 16 | id) == 0x10003 && Flag_Get(0x3E))
        return 1;
    return 0;
}

int DungeonMenu_IsBlockedByFlag42(int category, int id)
{
    if (!Item_IsInFlag42List(category, id))
        return 0;
    if (!Flag_Get(FLAG_ITEMS_LOCKED))
        return 0;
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
    LayoutRes_Load("interface/dungeon/i_dun_menu.dat", 0x31, (int)1);
    Mob_MoveRootParts((Script *)(void *)LayoutRes_Get(0x31, 1), (const Vec3A *)pos);
    Mob_SetFrame(LayoutRes_Get(0x31, 1), 25);
    Mob_SetPriority(LayoutRes_Get(0x31, 1), 5);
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
    if (g_DungeonMenu) {
        LayoutRes_Unload(0x31);
        Mob_Delete(g_DungeonMenu->mob);
        delete ((C *)g_DungeonMenu);
        g_DungeonMenu = 0;
    }
}

int DungeonMenu_Show(void)
{
    if (!g_DungeonMenu)
        return 0;
    Task_SetEnabled((Task *)g_DungeonMenu, 1);
    int shown = 1;
    g_DungeonMenu->step = 0;
    g_DungeonMenu->helpMode = g_DungeonMenu->tab = shown;
    g_DungeonMenu->tabCursor = 0;
    MenuIndicator_Init(&g_DungeonMenu->indicator);
    Layout_SetPriority(&g_DungeonMenu->indicator, 0xB);
    Layout_SetLayer(&g_DungeonMenu->indicator, 1);
    return shown;
}

void DungeonMenu_SetArea(int area, int f194)
{
    if (!g_DungeonMenu)
        return;
    g_DungeonMenu->area = area;
    g_DungeonMenu->f194 = f194;
}

DungeonMenu *DungeonMenu_Ctor(DungeonMenu *menu)
{
    Task_Ctor((Task *)menu, 0);
    menu->vtable = &DungeonMenu_vtable;
    Layout_Ctor(&menu->indicator);
    ScrollBar_Ctor(&menu->scrollBar);
    menu->listStep = 0;
    menu->area = -1;
    menu->scrollFlags = 0;
    return menu;
}

void DungeonMenu_Dtor(DungeonMenu *dungeonMenu, int flags)
{
    if (dungeonMenu) {
        dungeonMenu->vtable = DungeonMenu_vtable;
        ScrollBar_Dtor(&dungeonMenu->scrollBar, 2);
        Layout_Dtor(&dungeonMenu->indicator, 2);
        Task_Dtor((Task *)dungeonMenu, 0);
        if (flags & 1)
            Mem_Free(dungeonMenu);
    }
}

void DungeonMenu_SetupMob(DungeonMenu *dungeonMenu)
{
    dungeonMenu->mob = Mob_CreateOrFail(1, LayoutRes_Get(0x31, 1), -1, 0, 0);
    *dungeonMenu->mob->packs = 0x14;
    LayoutMob_SetLayer(dungeonMenu->mob, 1);
    REF(const char)
    names[9] = {"stock", "back", "help_base", "help", "help_icon", "list_base", "list_add", "list_no_00", "mp"};
    int images[9] = {0x1340044, 0x134000C, 0x134000C, 0x1090001, 0x1340011, 0x1090000, 0x134000C, 0x1340016, 0x1090020};
    for (int i = 0; i < 9; i++) {
        int part = Mob_FindPart(dungeonMenu->mob->layout, names[i]);
        if (part != -1) {
            Mob_SetPartFrame(dungeonMenu->mob->layout, part, images[i] >> 16);
            Mob_SetPartImage(dungeonMenu->mob->layout, part, 0, images[i]);
        }
    }
    LayoutMob_ShowPartNamed(dungeonMenu->mob, (Addr) "mp", 0);
    LayoutMob_ShowPartNamed(dungeonMenu->mob, (Addr) "stock", 0);
    LayoutMob_ShowPartNamed(dungeonMenu->mob, (Addr) "list_no_00", 0);
    Task_AddChild(g_RootTask, (Task *)dungeonMenu);
    Task_SetPriority((Task *)dungeonMenu, 7);
    Task_SetEnabled((Task *)dungeonMenu, 0);
}

void DungeonMenu_Close(DungeonMenu *menu)
{
    MenuIndicator_Release(&menu->indicator);
    ScrollBar_Release(&menu->scrollBar);
    Task_SetEnabled((Task *)menu, 0);
    GameState_Set(0);
}

struct Model;

inline void tint(DungeonMenu *dungeonMenu, LayoutColor color)
{
    for (int i = 0; i < dungeonMenu->indicator.partCount; i++) {
        Layout_SetPartAlpha(&dungeonMenu->indicator, i, color);
    }
}

void DungeonMenu_Update(DungeonMenu *menu)
{
    DungeonMenu_UpdateOpen(menu);
    MenuIndicator_Update(&menu->indicator);
    int part;
    if ((part = Mob_FindPart(menu->mob->layout, "csr")) != -1) {
        int row = 0;
        switch (menu->tab) {
        case 1:
            row = menu->itemCursor;
            break;
        case 2:
            row = menu->skillCursor;
            break;
        }
        LayoutColor color = Mob_GetPartColor(menu->mob->layout, part);
        tint(menu, color);
        Vec2A pos, target;
        Mob_GetPartPos(menu->mob->layout, part, &pos);
        target.x = pos.x;
        target.y = pos.y + 21 * row;
        menu->indicator.pos = target;
    }
    Mob_Update(menu->mob);
    Mob_UpdateParts((MobLayout *)menu->mob->layout, 0, 0, 0);
    ScrollBar_Update(&menu->scrollBar);
    part = Mob_FindPart(menu->mob->layout, "list_base");
    if (part != -1) {
        Vec2A pos, target;
        LayoutColor labelColor = Mob_GetPartColor(menu->mob->layout, part);
        Mob_GetPartPos(menu->mob->layout, part, &pos);
        ScrollBar_SetAlpha(&menu->scrollBar, labelColor.rgba[3]);
        target.x = pos.x + 353.0f;
        target.y = pos.y + 1.0f;
        ScrollBar_SetPos(&menu->scrollBar, &target);
    }
}

void DungeonMenu_Draw(DungeonMenu *dungeonMenu)
{
    int tab;
    Mob_Draw(dungeonMenu->mob->layout, 0.0f, 0.0f, 0);
    tab = dungeonMenu->tab;
    if (tab < 2) {
        if (tab > 0)
            DungeonMenu_DrawItemList(dungeonMenu);
    } else if (tab < 3) {
        DungeonMenu_DrawSkillList(dungeonMenu);
    }
    MenuIndicator_Draw(&dungeonMenu->indicator);
    DungeonMenu_DrawHelp(dungeonMenu);
}

void DungeonMenu_DrawHelp(DungeonMenu *menu)
{
    int part = Mob_FindPart(menu->mob->layout, "help_font");
    if (part == -1)
        return;
    switch (menu->helpMode) {
    case 1: {
        ItemParam *item = (ItemParam *)Item_GetOwnedInCategory(menu->itemRow, 1, 0);
        if (!item)
            return;
        DungeonMenu_DrawTextAtPart(menu, menu->mob, 0.0f, 0.0f, -1, part, item->help, -1, 0);
        break;
    }
    case 2: {
        Addr id = Master_GetEquipSkill(Actor_FindByKind(ACTOR_KIND_PLAYER), menu->skillRow, 1);
        DungeonMenu_DrawTextAtPart(menu, menu->mob, 0.0f, 0.0f, -1, part, ChaData_Text4(id), -1, 0);
        break;
    }
    }
}

void DungeonMenu_ScrollList(DungeonMenu *menu, int index)
{
    int part = Mob_FindPart(menu->mob->layout, "list_add");
    if (part != -1) {
        Vec4 position;
        position.x = 0.0f;
        position.y = (float)(21 * index);
        position.z = 0.0f;
        Mob_SetPartOffset(menu->mob->layout, part, &position);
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
    REF(Entry) entries;
};

struct Owner {
    int f0;
    REF(Table) table;
};

void DungeonMenu_DrawTextAtPart(
    DungeonMenu *dungeonMenu, Mob *mob, float x, float y, int maxChars, int index, const char *text, int rgb, int align)
{
    void *self = dungeonMenu;
    Owner *owner = (Owner *)mob;
    Entry *entry = &owner->table->entries[index];
    Text_Draw(x + entry->x, y + (entry->y + 8.0f), 1.0f, 1.0f, maxChars, -1, text, align,
        entry->alpha << 24 | ((rgb >> 16) & 0xFF) << 16 | ((rgb >> 8) & 0xFF) << 8 | (rgb & 0xFF), 0, 0x200000, 1,
        entry->layer, 0, 0);
}

int DungeonMenu_CanUseItem(DungeonMenu *dungeonMenu)
{
    ItemParam *item = (ItemParam *)Item_GetOwnedInCategory(dungeonMenu->itemRow, 0x1, 0);
    if (item == 0) {
        return 0;
    }
    int isItemBlocked = DungeonMenu_IsItemBlocked(dungeonMenu, item->category, item->id);
    if (isItemBlocked != 0) {
        return 0;
    }
    int canApplyEffect = DungeonMenu_CanApplyEffect(dungeonMenu, item->effectOp, item->target);
    return canApplyEffect;
}

int DungeonMenu_CanUseSkill(DungeonMenu *dungeonMenu, int row)
{
    void *actor = Actor_FindByKind(ACTOR_KIND_PLAYER);
    int selected = dungeonMenu->skillRow;
    void *skill;
    int effectOp, target;
    if (row >= 0)
        selected = row;
    int blocked = 1;
    skill = (void *)Master_GetEquipSkill((Actor *)actor, selected, 1);
    if (DungeonMenu_IsSkillBlocked(dungeonMenu, (Addr)skill) == blocked)
        return 0;
    effectOp = SkillData_Get0E((Addr)skill);
    target = SkillData_Get0C((Addr)skill);
    return DungeonMenu_CanApplyEffect(dungeonMenu, effectOp, target);
}

int DungeonMenu_IsSkillBlocked(DungeonMenu *dungeonMenu, Addr skillId)
{
    return Skill_IsBlocked(skillId);
}

int DungeonMenu_IsItemBlocked(DungeonMenu *dungeonMenu, int category, int id)
{
    if (DungeonMenu_IsBlockedByFlag3E(category, id))
        return 1;
    if (DungeonMenu_IsBlockedByFlag42(category, id))
        return 1;
    return 0;
}

inline bool IsPressed(int button)
{
    return g_Pad.btn[button].pressed == PAD_PRESSED;
}

inline void Play_(int id, bool isCommon)
{
    Sound_PlaySeIndex(g_Sound, id, isCommon, 0, 0x7F, 0x40);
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
    int changed;
    switch (dungeonMenu->step) {
    case 0: {
        Play(0x21);
        Mob_Play(g_DungeonMenu->mob, -1, 7, 0);
        dungeonMenu->step = 1;
        dungeonMenu->skillRow = dungeonMenu->tabCursor = 0;
        dungeonMenu->skillCursor = 0;
        dungeonMenu->skillCount = Player_GetSkillCount();
        dungeonMenu->visibleSkills = 6;
        dungeonMenu->visibleSkills = Min(dungeonMenu->skillCount, 6);
        dungeonMenu->itemCursor = dungeonMenu->itemRow = 0;
        dungeonMenu->itemCount = Item_CountOwnedInCategory(1);
        dungeonMenu->visibleItems = 6;
        changed = dungeonMenu->itemCount;
        dungeonMenu->visibleItems = Min(changed, 6);
        float width = 126.0f, height = changed * 21;
        ScrollBar_Setup(&dungeonMenu->scrollBar, width, height, changed, 0xFF92C928, 0xFF293E00);
        ScrollBar_SetLayer(&dungeonMenu->scrollBar, 1);
        ScrollBar_SetPriority(&dungeonMenu->scrollBar, 5);
        ScrollBar_SetAdditive(&dungeonMenu->scrollBar);
        Shop_UpdateTabAndHelpIcons((Shop *)dungeonMenu);
        DungeonMenu_ScrollList(dungeonMenu, 0);
        dungeonMenu->listStep = 10;
        break;
    }
    case 1:
        if (dungeonMenu->mob->flags & MOB_ENDED)
            dungeonMenu->step = 10;
        break;
    case 10:
        changed = 0;
        if (dungeonMenu->listStep == 10) {
            if (IsPressed(PAD_CROSS)) {
                Play(5);
                Mob_Play(dungeonMenu->mob, -1, 8, 0);
                dungeonMenu->step = 20;
            } else if (IsPressed(PAD_LEFT) || IsPressed(PAD_L)) {
                if (--dungeonMenu->tabCursor <= -1)
                    dungeonMenu->tabCursor = 1;
                changed = 1;
            } else if (IsPressed(PAD_RIGHT) || IsPressed(PAD_R)) {
                if (++dungeonMenu->tabCursor > 1) {
                    dungeonMenu->tabCursor = 0;
                }
                changed = 1;
            }
            if (changed) {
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
        if (dungeonMenu->mob->flags & MOB_ENDED)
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

inline void ScrollItemBar(DungeonMenu *dungeonMenu, int direction)
{
    if (direction < 0) {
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
            if (IsPressed(PAD_CIRCLE)) {
                if (!DungeonMenu_CanUseItem(dungeonMenu)) {
                    Play(7, true);
                } else {
                    Play(3, false);
                    dungeonMenu->listStep = 30;
                }
            } else if (Pad_IsFastRepeat((PadRepeat *)&g_Pad, PAD_UP)) {
                int scrollFlags = dungeonMenu->scrollFlags;
                dungeonMenu->itemRow--;
                int newFlags = 1 | scrollFlags;
                if (dungeonMenu->itemRow <= -1) {
                    if (scrollFlags & 1) {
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
                dungeonMenu->scrollFlags = newFlags;
                dir = -1;
            } else if (Pad_IsFastRepeat((PadRepeat *)&g_Pad, PAD_DOWN)) {
                dungeonMenu->itemRow++;
                bool pastEnd = dungeonMenu->itemRow >= dungeonMenu->itemCount;
                int newFlags = dungeonMenu->scrollFlags | 1;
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
                dungeonMenu->scrollFlags = newFlags;
                dir = 1;
            }
            if (dir && old != dungeonMenu->itemRow) {
                ScrollItemBar(dungeonMenu, dir);
                Play(2, true);
                DungeonMenu_ScrollList(dungeonMenu, dungeonMenu->itemCursor);
            }
        } else if (IsPressed(PAD_CIRCLE)) {
            Play(7, true);
        }
        break;
    case 30:
        dungeonMenu->listStep = 31;
        break;
    case 31:
        if (*((int *)dungeonMenu->mob) & 2) {
            Item *item = (Item *)Item_GetOwnedInCategory(dungeonMenu->itemRow, 1, 0);
            int consumes = 1;
            if (item) {
                Actor *actor = Actor_FindByKind(ACTOR_KIND_PLAYER);
                if (actor) {
                    actor->usedItemCategory = item->a;
                    actor->usedItemId = item->b;
                    int frames = (int)(0.5f * MotionSet_GetLength(actor->motionSet, -1, 0x5DC));
                    Actor_SetAction(actor, ACTION_USE_ITEM, 1);
                    if (frames == 0)
                        frames = 45;
                    ActorMgr_RequestHidden(actor, frames, 1);
                }
                if (((item->a << 16) | item->b) == 0x10003 && (Field_GetFlags() & 0x100000))
                    consumes = 0;
                if (consumes == 1) {
                    Inventory_Add(item->a, item->b, -1);
                    Var_CountItemUse(1);
                }
            }
            DungeonMenu_Close(dungeonMenu);
        }
        break;
    }
}

inline int Max0(int value)
{
    int result = 0;
    if (value >= 0)
        result = value;
    return result;
}

void DungeonMenu_UpdateSkillList(DungeonMenu *dungeonMenu)
{
    switch (dungeonMenu->listStep) {
    case 10: {
        int count = dungeonMenu->skillCount;
        int isPressed = IsPressed(PAD_CIRCLE);
        if (count) {
#ifdef CCC_PORT
            MenuPointer_ReportList(&dungeonMenu->skillRow, dungeonMenu->skillRow, count, dungeonMenu->skillCursor,
                dungeonMenu->visibleSkills);
#endif
            int moved = 0;
            int oldRow = dungeonMenu->skillRow;
            if (isPressed) {
                if (DungeonMenu_CanUseSkill(dungeonMenu, -1)) {
                    Actor *actor = Actor_FindByKind(ACTOR_KIND_PLAYER);
                    int cost = Skill_GetMpCost(Master_GetEquipSkill(actor, dungeonMenu->skillRow, 1), actor, 0);
                    int mp = Chara_GetMp(actor);
                    if (mp < cost) {
                        Play(7, true);
                        break;
                    }
                    Play(3, false);
                    dungeonMenu->listStep = 30;
                } else {
                    Play(7, true);
                }
            } else if (IsPressed(PAD_UP)) {
                if (--dungeonMenu->skillRow < 0) {
                    dungeonMenu->skillRow = count - 1;
                    dungeonMenu->skillCursor = dungeonMenu->visibleSkills - 1;
                } else {
                    dungeonMenu->skillCursor = Max0(--dungeonMenu->skillCursor);
                }
                moved = 1;
            } else if (IsPressed(PAD_DOWN)) {
                if (++dungeonMenu->skillRow >= count) {
                    dungeonMenu->skillRow = 0;
                    dungeonMenu->skillCursor = 0;
                } else {
                    if (++dungeonMenu->skillCursor >= dungeonMenu->visibleSkills)
                        dungeonMenu->skillCursor = dungeonMenu->visibleSkills - 1;
                }
                moved = 1;
            }
            if (moved && oldRow != dungeonMenu->skillRow) {
                Play(2, true);
                DungeonMenu_ScrollList(dungeonMenu, dungeonMenu->skillCursor);
            }
        } else if (isPressed) {
            Play(7, true);
        }
        break;
    }
    case 30:
        dungeonMenu->listStep = 31;
        break;
    case 31:
        if (dungeonMenu->mob->flags & MOB_ENDED) {
            Actor *actor = Actor_FindByKind(ACTOR_KIND_PLAYER);
            void *equipSkill = (void *)Master_GetEquipSkill(actor, dungeonMenu->skillRow, 1);
            int cost = Skill_GetMpCost((Addr)equipSkill, actor, 0);
            if (!(Chara_GetMp(actor) < cost) && actor) {
                Chara_AddMp(actor, -cost);
                actor->usedSkill = (Addr)equipSkill;
                actor->skillCost = cost;
                if (actor->partner)
                    actor->partner->usedSkill = (Addr)equipSkill;
                void *motionSet = actor->motionSet;
                int frames =
                    (int)(MotionSet_GetLength((MotionSet *)motionSet, -1, SkillData_Get18((Addr)equipSkill)) * 0.5f);
                if (frames == 0)
                    frames = 45;
                Actor_SetAction(actor, ACTION_USE_SKILL, 1);
                ActorMgr_RequestHidden(actor, frames, 1);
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
    LayoutColor countColor, iconColor;
    int count;
    Vec2A partPos, countPos, iconPos;
    int part;
    int first = dungeonMenu->itemRow - dungeonMenu->itemCursor;
    if (dungeonMenu->itemCount != 0) {
        part = Mob_FindPart(dungeonMenu->mob->layout, "list_no_00");
        if (part == -1)
            return;
        countColor = Mob_GetPartColor(dungeonMenu->mob->layout, part);
        Mob_GetPartPos(dungeonMenu->mob->layout, part, &partPos);
        countPos.x = partPos.x + 8.0f;
        countPos.y = partPos.y - 2.0f;
        part = Mob_FindPart(dungeonMenu->mob->layout, "icon");
        if (part == -1)
            return;
        iconColor = Mob_GetPartColor(dungeonMenu->mob->layout, part);
        Mob_GetPartPos(dungeonMenu->mob->layout, part, &partPos);
        iconPos.x = partPos.x;
        iconPos.y = partPos.y;
        int layer = Mob_GetPartPriority(dungeonMenu->mob->layout, part);
        TexRef *iconImage = TexBank_GetImage(0x1340006);
        TexRef *countImage = TexBank_GetImage(0x1340044);
        part = Mob_FindPart(dungeonMenu->mob->layout, "list_font");
        if (part != -1) {
            int normal = (countColor.rgba[3] << 24) | 0xF0F0F0;
            int selected = (countColor.rgba[3] << 24) | 0x48300D;
            int disabled = (countColor.rgba[3] << 24) | 0x808080;
            for (int i = 0; i < 6; i++) {
                DrawItemListItem *item = (DrawItemListItem *)Item_GetOwnedInCategory(first + i, 1, &count);
                if (item) {
                    int color = normal;
                    float rowY = (float)(21 * i);
                    if (i == dungeonMenu->itemCursor)
                        color = selected;
                    if (DungeonMenu_IsItemBlocked(dungeonMenu, item->a, item->b))
                        color = disabled;
                    DungeonMenu_DrawTextAtPart(
                        dungeonMenu, dungeonMenu->mob, 0.0f, rowY, 15, part, item->name, color, 0);
                    Number_Draw(&countPos, count, 1, 1, color, 1, 15);
                    if (iconImage) {
                        float scaleX = 1.0f, scaleY = 1.0f, angle = 0.0f;
                        float iconX = iconPos.x + (float)iconImage->halfWidth;
                        float iconY = iconPos.y + (float)iconImage->halfHeight + rowY;
                        Gfx_DrawSprite(iconX, iconY, scaleX, scaleY, angle, iconColor.word, 0, 0, 0x1340006, 1, layer);
                    }
                    if (countImage)
                        Gfx_DrawSprite(iconPos.x - 240.0f + 136.0f + 240.0f + 123.0f + (float)countImage->halfWidth,
                            iconPos.y - 136.0f + 38.0f + 136.0f + -35.0f + 2.0f + (float)countImage->halfHeight + rowY,
                            1.0f, 1.0f, 0.0f, color, 0, 0, 0x1340044, 1, layer);
                    countPos.y += 21.0f;
                }
            }
        }
    } else {
        part = Mob_FindPart(dungeonMenu->mob->layout, "list_font");
        if (part != -1)
            DungeonMenu_DrawTextAtPart(
                dungeonMenu, dungeonMenu->mob, 0.0f, 0.0f, 15, part, "-NO DATA-", 0xFFF0F0F0, 16);
    }
    if (dungeonMenu->itemCount)
        ScrollBar_Draw(&dungeonMenu->scrollBar);
}

int DungeonMenu_CanApplyEffect(DungeonMenu *menu, int effectOp, int target)
{
    int missing = 0;
    REF(Actor) actors[2] = {0, 0};
    Actor *first = Actor_FindByKind(ACTOR_KIND_PLAYER);
    int canApply = 1;
    Actor *second = Actor_FindByKind(ACTOR_KIND_SERVANT);
    int i, stop = 0;
    switch (effectOp) {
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
        return canApply;
    default:
        return canApply;
    }

    for (i = 0; i < 2; i++) {
        if (!actors[i])
            continue;
        switch (effectOp) {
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
        return canApply;
    }
    return 0;
}

void DungeonMenu_DrawSkillList(DungeonMenu *dungeonMenu)
{
    LayoutColor partColor;
    Vec2A partPos, costPos, iconPos;
    int part, textPart;
    void *player = Actor_FindByKind(ACTOR_KIND_PLAYER);
    int first = dungeonMenu->skillRow - dungeonMenu->skillCursor;
    if (dungeonMenu->skillCount != 0) {
        int shownCount = dungeonMenu->skillCount < 7 ? dungeonMenu->skillCount : 7;
        part = Mob_FindPart(dungeonMenu->mob->layout, "list_no_00");
        if (part == -1)
            return;
        textPart = Mob_FindPart(dungeonMenu->mob->layout, "icon");
        if (textPart == -1)
            return;
        partColor = Mob_GetPartColor(dungeonMenu->mob->layout, textPart);
        Mob_GetPartPos(dungeonMenu->mob->layout, textPart, &partPos);
        iconPos.x = partPos.x;
        iconPos.y = partPos.y;
        int layer = Mob_GetPartPriority(dungeonMenu->mob->layout, textPart);
        textPart = Mob_FindPart(dungeonMenu->mob->layout, "list_font");
        if (textPart == -1)
            return;
        Mob_GetPartPos(dungeonMenu->mob->layout, part, &partPos);
        costPos.x = partPos.x + 8.0f;
        costPos.y = partPos.y - 2.0f;
        Vec2A mpPos;
        mpPos.x = 0.0f;
        mpPos.y = 0.0f;
        LayoutMob_GetPartPosNamed(dungeonMenu->mob, (Addr) "mp", (Vec4 *)&mpPos);
        for (int i = 0; i < shownCount; i++) {
            int textColor, iconColor;
            int row = first + i;
            Addr id = Master_GetEquipSkill((Actor *)player, row, 1);
            int cost = Skill_GetMpCost(id, (Actor *)player, 0);
            int offsetY = 21 * i;
            if (!DungeonMenu_CanUseSkill(dungeonMenu, row)) {
                textColor = (partColor.rgba[3] << 24) | 0x808080;
                iconColor = textColor;
            } else if (Chara_GetMp((Actor *)player) < cost) {
                textColor = (partColor.rgba[3] << 24) | 0x808080;
                iconColor = textColor;
            } else {
                textColor = (partColor.rgba[3] << 24) | 0xF0F0F0;
                iconColor = partColor.word;
                if (i == dungeonMenu->skillCursor)
                    textColor = (partColor.rgba[3] << 24) | 0x48300D;
            }
            DungeonMenu_DrawTextAtPart(
                dungeonMenu, dungeonMenu->mob, 0.0f, offsetY, 15, textPart, ChaData_Text0(id), textColor, 16);
            Number_Draw(&costPos, cost, 1, 1, textColor, 1, 15);
            int image = 0x1090020;
            TexRef *tex = TexBank_GetImage(image);
            if (tex) {
                float x = mpPos.x + (float)tex->halfWidth;
                float y = mpPos.y + (float)tex->halfHeight + offsetY;
                Gfx_DrawSprite(x, y, 1.0f, 1.0f, 0.0f, textColor, 0, 0, image, 1, layer);
            }
            image = Skill_GetIcon(id);
            tex = TexBank_GetImage(image);
            if (tex) {
                float x = iconPos.x + (float)tex->halfWidth;
                float y = iconPos.y + (float)tex->halfHeight + offsetY;
                Gfx_DrawSprite(x, y, 1.0f, 1.0f, 0.0f, iconColor, 0, 0, image, 1, layer);
            }
            costPos.y += 21.0f;
        }
    } else {
        int emptyPart = Mob_FindPart(dungeonMenu->mob->layout, "list_font");
        if (emptyPart != -1)
            DungeonMenu_DrawTextAtPart(
                dungeonMenu, dungeonMenu->mob, 0.0f, 0.0f, 15, emptyPart, "-NO DATA-", 0xFFF0F0F0, 16);
    }
}
