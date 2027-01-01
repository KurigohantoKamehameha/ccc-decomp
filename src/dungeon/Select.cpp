#include "game/addr.h"
#include "game/select.h"
#include "game/field_funcs.h"
#include "game/field_ui_funcs.h"
#include "game/flag_funcs.h"
#include "game/game_state_funcs.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/mem_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/mob_layout.h"
#include "game/mob_part.h"
#include "game/pad_funcs.h"
#include "game/pad_repeat.h"
#include "game/render_task_funcs.h"
#include "game/save.h"
#include "game/screen_fx_funcs.h"
#include "game/select_funcs.h"
#include "game/select_globals.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/string_list_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/text_funcs.h"
#include "game/types.h"
#include "game/pad_buttons.h"
#ifdef CCC_PORT
#include "menu_pointer.h"
#endif

extern "C" {
extern PadRepeat g_Pad;
extern int g_SelectNameParts[5];
extern int g_SelectFontParts[5];
}

void Select_LoadAssets(void)
{
    float position[4];
    position[0] = 240.0f;
    position[1] = 136.0f;
    position[2] = 0.0f;
    g_SelectText = StringList_Load("interface/select/i_move.bin");
    LayoutRes_Load("interface/select/i_move.dat", 0x33, (int)1);
    Mob_MoveRootParts((Script *)(void *)LayoutRes_Get(0x33, 1), (const Vec3A *)position);
    Mob_SetFrame(LayoutRes_Get(0x33, 1), 0x112);
    Mob_SetPriority(LayoutRes_Get(0x33, 1), 0);
    Mob_SetPartFlags(LayoutRes_Get(0x33, 1), 0x200);
}

void Select_Open(void)
{
    Select *select = 0;
    Select *memory = (Select *)Mem_New(sizeof(Select));
    if (memory) {
        Select_Ctor(memory);
        select = memory;
    }
    g_Select = select;
    Select_CreateMob(select);
}

struct S1;

struct S1 {
    char pad0[0x34];
    unsigned char done;
    char pad35[0x17];
    int mob;
};

void Select_Close(void)
{
    if (!((g_Select) == 0)) {
        Mob_Delete((Mob *)AS_POINTER(((S1 *)g_Select)->mob));
        MenuIndicator_Release((Layout *)((char *)((S1 *)g_Select) + 80));
        ((S1 *)g_Select)->done = 0x1;
        g_Select = 0;
    }
}

int Select_Show(void)
{
    if (!g_Select)
        return 0;
    FieldUi_Disable(0);
    Field_RunScript(2);
    Task_SetEnabled((Task *)g_Select, 1);
    ((Select *)g_Select)->step = 0;
    ((Select *)g_Select)->targetRow = (int)Select_GetCurrentArea((Select *)g_Select);
    ((Select *)g_Select)->row = 0;
    ((Select *)g_Select)->previousRow = 0;
    Select_PositionCursor((Select *)g_Select, 0);
    return 1;
}

Select *Select_Ctor(Select *select)
{
    Task_Ctor((Task *)select, 0);
    select->vtable = Select_vtable;
    Layout_Ctor((Layout *)select->indicator);
    select->mob = 0;
    select->targetRow = -1;
    select->row = 0;
    select->previousRow = 0;
    select->step = 0;
    return select;
}

void Select_JumpToArea(Select *select)
{
    int selectedAreaId = Select_GetSelectedAreaId(select);
    int entryPoint = Select_GetEntryPoint(select);
    Field_RequestArea(selectedAreaId, entryPoint);
}

void Select_CreateMob(Select *select)
{
    Mob *mob = Mob_CreateOrFail(1, LayoutRes_Get(0x33, 1), -1, 0, 0);
    int pack = 0x18;
    select->mob = mob;
    *mob->packs = pack;
    Layout *indicator = (Layout *)select->indicator;
    MenuIndicator_Init(indicator);
    Layout_SetPriority(indicator, ((MobLayout *)select->mob->layout)->parts->priority);
    Layout_SetLayer(indicator, select->mob->layout->layer);
    Task_AddChild(g_RootTask, (Task *)select);
    Task_SetPriority((Task *)select, 4);
    Task_SetEnabled((Task *)select, 0);
}

int Select_GetCurrentArea(Select *select)
{
    switch (g_GameState.area) {
    case 0x19:
        return 0;
    case 0x1A:
        return 1;
    case 0x18:
        return 2;
    case 0x20:
    case 0x21:
        return 3;
    case 0x1E:
    case 0x23:
        return 4;
    }
    return -1;
}

int Select_GetAreaId(Select *select, int row)
{
    switch (row) {
    case 0:
        return 0x19;
    case 1:
        return 0x1A;
    case 2:
        return 0x18;
    case 3: {
        int area = -1;
        if (!Flag_Get(0x11DB)) {
            area = Flag_Get(0x8B) ? 0x21 : 0x20;
        }
        return area;
    }
    case 4: {
        if (Flag_Get(0x2A)) {
            if (Flag_Get(0x11DB))
                return 0x1E;
            return -1;
        }
        return Flag_Get(0x66) ? 0x23 : 0x1E;
    }
    }
    return -1;
}

int Select_GetSelectedAreaId(Select *select)
{
    return Select_GetAreaId(select, select->row);
}

int Select_GetEntryPoint(Select *select)
{
    switch (select->row) {
    case 0:
        return 4;
    case 1:
        return 0;
    case 2:
        return 1;
    case 3:
        return Flag_Get(0x2A) == 0;
    case 4:
        return 1;
    }
    return 0;
}

void Select_PositionCursor(Select *screen, int play)
{
    Vec4 position;
    int part;
    if (play)
        Mob_Play(screen->mob, -1, 0, 0);
    part = Mob_FindPart(screen->mob->layout, "list_add");
    position.x = 0.0f;
    position.y = (float)screen->row * 21.0f;
    position.z = 0.0f;
    if (part != -1)
        Mob_SetPartOffset(screen->mob->layout, part, &position);
    part = Mob_FindPart(screen->mob->layout, "cursor");
    if (part != -1)
        Mob_SetPartOffset(screen->mob->layout, part, &position);
}

int Select_GetItemColor(Select *select, int id)
{
    if (Select_GetCurrentArea(select) == id || Select_GetAreaId(select, id) < 0)
        return 0xFF808080;
    if (select->row == id)
        return 0xFF48300D;
    return -1;
}

void Select_DrawTextAtPart(Select *select, Mob *mob, int x, int y, const char *name, const char *text, int rgb)
{
    int index = Mob_FindPart(mob->layout, name);
    if (index == -1)
        return;
    {
        MobPart *part = &(((MobLayout *)mob->layout)->parts)[index];
        float partX = part->mtx[12];
        float partY = part->mtx[13];
        int color =
            (part->color.rgba[3] << 24) | (((rgb >> 16) & 0xFF) << 16) | (((rgb >> 8) & 0xFF) << 8) | (rgb & 0xFF);
        Text_Draw(part->mtx[12] + x, part->mtx[13] + 8.0f + y + 1.0f, 1.0f, 1.0f, 0xF, -1, text, 0, color, 0, 0x200000,
            0, part->priority, 0, 0);
    }
}

static inline void play_se(int id, unsigned char bank)
{
    Sound_PlaySeIndex(g_Sound, id, bank, 0, 0x7F, 0x40);
}

void Select_Update(Select *select)
{
    switch (select->step) {
    case 0:
        select->mob->flags &= ~MOB_LOOPS;
        Mob_Play((Mob *)(Addr)(select->mob), -1, 1, 0);
        select->step = 1;
        play_se(0, 0);
        break;
    case 1:
        if (select->mob->flags & MOB_ENDED) {
            select->step = 0xA;
        }
        break;
    case 0xA: {
        int moved = 0;
#ifdef CCC_PORT
        MenuPointer_ReportList(select, select->row, 5, select->row, 5);
#endif
        if ((unsigned char)(g_Pad.buttons[PAD_CIRCLE].state == 0)) {
            int areaId = Select_GetSelectedAreaId(select);
            if (select->targetRow != select->row && areaId >= 0) {
                select->step = 0x14;
                ScreenFx_StartFade(0, 0xFF000000U, 0x10, 0);
                Sound_SetStreamVolume((Addr)g_Sound, 0, 0x10, 0x2A);
                play_se(3, 0);
            } else {
                play_se(7, 1);
            }
        } else if ((unsigned char)(g_Pad.buttons[PAD_CROSS].state == 0)) {
            play_se(5, 0);
            Mob_Play((Mob *)(Addr)(select->mob), -1, 2, 0);
            select->step = 0x1E;
        } else if (Pad_IsMenuRepeat(&g_Pad, PAD_UP)) {
            select->previousRow = select->row;
            select->row--;
            moved = 1;
        } else if (Pad_IsMenuRepeat(&g_Pad, PAD_DOWN)) {
            select->previousRow = select->row;
            select->row++;
            moved = 1;
        }
        if (moved) {
            play_se(2, 1);
            if (select->row >= 5) {
                select->row = 0;
            } else if (select->row < 0) {
                select->row = 4;
            }
            Select_PositionCursor(select, 1);
        }
        break;
    }
    case 0x14:
        if (ScreenFx_IsFadeDone()) {
            Select_JumpToArea(select);
            Task_SetEnabled((Task *)select, 0);
        }
        break;
    case 0x1E:
        if (select->mob->flags & MOB_ENDED) {
            GameState_Set(0);
            FieldUi_Enable();
            Task_SetEnabled((Task *)select, 0);
        }
        break;
    }
    Mob_Update(select->mob);
    RenderTask_UpdateAll((MobLayout *)(select->mob->layout));
    Mob_UpdateParts((MobLayout *)(select->mob->layout), 0, 0, 0);
    MenuIndicator_Update((Layout *)select->indicator);
    Select_UpdateLayout(select);
}

void Select_Dtor(Select *select, int flags)
{
    if (select) {
        select->vtable = Select_vtable;
        Layout_Dtor((Layout *)select->indicator, 2);
        Task_Dtor((Task *)select, 0);
        if (flags & 1)
            Mem_Free(select);
    }
}

void Select_UpdateItemColors(Select *select)
{
    unsigned int col[5];
    unsigned int i, j, k;
    for (i = 0; i < 5; i++)
        col[i] = Select_GetItemColor(select, i);
    for (j = 0; j < 5; j++) {
        LayoutColor color;
        LayoutColor partColor;
        color.word = col[j];
        partColor = LayoutMob_GetPartColorNamed(select->mob, (const char *)AS_POINTER(g_SelectNameParts[j]));
        color.rgba[3] = partColor.rgba[3];
        if (color.rgba[0] == 0xFF && color.rgba[1] == 0xFF && color.rgba[2] == 0xFF) {
            color.rgba[0] = partColor.rgba[0];
            color.rgba[1] = partColor.rgba[1];
            color.rgba[2] = partColor.rgba[2];
        }
        LayoutMob_SetPartColorNamed(select->mob, (const char *)AS_POINTER(g_SelectNameParts[j]), color);
    }
    Mob_Draw(select->mob->layout, 0, 0.0f, 0.0f);
    for (k = 0; k < 5; k++)
        Select_DrawTextAtPart(select, select->mob, 0, 0, (const char *)AS_POINTER(g_SelectFontParts[k]),
            (const char *)(Addr)StringList_Get((StringList *)AS_POINTER(g_SelectText), k), col[k]);
    MenuIndicator_Draw((Layout *)select->indicator);
}
