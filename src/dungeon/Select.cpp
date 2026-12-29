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
#include "game/render_task_funcs.h"
#include "game/save.h"
#include "game/screen_fx_funcs.h"
#include "game/select_funcs.h"
#include "game/select_globals.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/types.h"

extern "C" {
extern int StringList_Load(char *path);
int Text_Draw(float, float, float, float, int, int, const char *, int, int, int, int, int, int, int, int);
}

void Select_LoadAssets(void)
{
    float position[4];
    position[0] = 240.0f;
    position[1] = 136.0f;
    position[2] = 0.0f;
    D_08A29520 = StringList_Load("interface/select/i_move.bin");
    LayoutRes_Load("interface/select/i_move.dat", 0x33, (void *)1);
    Mob_MoveRootParts((Script *)(void *)LayoutRes_Get(0x33, 1), (const Vec3A *)position);
    Mob_SetFrame((Script *)(void *)LayoutRes_Get(0x33, 1), 0x112);
    Mob_SetPriority((Script *)(void *)LayoutRes_Get(0x33, 1), 0);
    Mob_SetPartFlags((Script *)(void *)LayoutRes_Get(0x33, 1), 0x200);
}

void Select_Open(void)
{
    int temp_v0;
    int var_s1;

    var_s1 = 0;
    temp_v0 = (int)(Mem_New(0xC0));
    if (temp_v0 != 0) {
        Select_Ctor(temp_v0);
        var_s1 = temp_v0;
    }
    D_08A29524 = (void *)var_s1;
    Select_CreateMob(var_s1);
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
    if (!(((S1 *)D_08A29524) == 0)) {
        Mob_Delete((Mob *)((S1 *)D_08A29524)->mob);
        MenuIndicator_Release((Layout *)((char *)((S1 *)D_08A29524) + 80));
        ((S1 *)D_08A29524)->done = 0x1;
        D_08A29524 = 0;
    }
}

int Select_Show(void)
{
    if (!D_08A29524)
        return 0;
    FieldUi_Disable(0);
    Field_RunScript(2);
    Task_SetEnabled((Task *)D_08A29524, 1);
    ((Select *)D_08A29524)->step = 0;
    ((Select *)D_08A29524)->targetRow = (int)Select_GetCurrentArea((Select *)D_08A29524);
    ((Select *)D_08A29524)->row = 0;
    ((Select *)D_08A29524)->previousRow = 0;
    Select_PositionCursor((Select *)D_08A29524, 0);
    return 1;
}

int Select_Ctor(int param_1)
{
    Task_Ctor((Task *)param_1, 0);
    *(unsigned char **)(param_1 + 0x44) = (unsigned char *)&Select_vtable;
    Layout_Ctor((Layout *)(param_1 + 0x50));
    *(unsigned int *)(param_1 + 0x4c) = 0;
    *(unsigned int *)(param_1 + 0xb0) = 0xffffffff;
    *(unsigned int *)(param_1 + 0xb4) = 0;
    *(unsigned int *)(param_1 + 0xb8) = 0;
    *(unsigned int *)(param_1 + 0x48) = 0;
    return param_1;
}

void Select_JumpToArea(Select *select)
{
    int r0 = Select_GetSelectedAreaId(select);
    int r1 = Select_GetEntryPoint(select);
    Field_RequestArea(r0, r1);
}

void Select_CreateMob(int param_1)
{
    unsigned int uVar1;
    int new_var;
    int iVar2;
    uVar1 = (unsigned int)LayoutRes_Get(0x33, 1);
    iVar2 = (int)Mob_CreateOrFail(1, (Script *)uVar1, 0xffffffff, 0, 0);
    new_var = 0x18;
    *((int *)(param_1 + 0x4c)) = iVar2;
    *(*((unsigned int **)(iVar2 + 0x1c))) = new_var;
    iVar2 = param_1 + 0x50;
    MenuIndicator_Init((Layout *)iVar2);
    Layout_SetPriority((Layout *)iVar2,
        *((unsigned int *)((*((int *)((*((int *)((*((int *)(param_1 + 0x4c))) + 4))) + 0x88))) + 0x10)));
    Layout_SetLayer((Layout *)iVar2, *((unsigned int *)((*((int *)((*((int *)(param_1 + 0x4c))) + 4))) + 0xd0)));
    Task_AddChild((Task *)g_RootTask, (Task *)param_1);
    Task_SetPriority((Task *)param_1, 4);
    Task_SetEnabled((Task *)param_1, 0);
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

int Select_GetAreaId(Select *select, int p1)
{
    switch (p1) {
    case 0:
        return 0x19;
    case 1:
        return 0x1A;
    case 2:
        return 0x18;
    case 3: {
        int r = -1;
        if (!Flag_Get(0x11DB)) {
            r = Flag_Get(0x8B) ? 0x21 : 0x20;
        }
        return r;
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

int Select_GetSelectedAreaId(Select *p0)
{
    int r0 = Select_GetAreaId(p0, p0->row);
    return r0;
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
        Mob_Play(((Mob *)screen->mob), -1, 0, 0);
    part = Mob_FindPart(((Mob *)screen->mob)->layout, "list_add");
    position.x = 0.0f;
    position.y = (float)screen->row * 21.0f;
    position.z = 0.0f;
    if (part != -1)
        Mob_SetPartOffset(((Mob *)screen->mob)->layout, part, &position);
    part = Mob_FindPart(((Mob *)screen->mob)->layout, "cursor");
    if (part != -1)
        Mob_SetPartOffset(((Mob *)screen->mob)->layout, part, &position);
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
    int i = Mob_FindPart((Script *)((MobLayout *)mob->layout), name);
    if (i == -1)
        return;
    {
        MobPart *part = &((MobPart *)((MobLayout *)mob->layout)->parts)[i];
        float px = part->mtx[12];
        float py = part->mtx[13];
        int c = (part->color.rgba[3] << 24) | (((rgb >> 16) & 0xFF) << 16) | (((rgb >> 8) & 0xFF) << 8) | (rgb & 0xFF);
        Text_Draw(part->mtx[12] + x, part->mtx[13] + 8.0f + y + 1.0f, 1.0f, 1.0f, 0xF, -1, text, 0, c, 0, 0x200000, 0,
            part->priority, 0, 0);
    }
}

typedef struct Pad {
    char pad00[0x54];
    int circlePressed;
    int pad58;
    int crossPressed;
} Pad;

extern "C" {
extern Pad g_Pad;
}

static inline void play_se(int id, unsigned char bank)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, bank, 0, 0x7F, 0x40);
}

void Select_Update(Select *select)
{
    switch (select->step) {
    case 0:
        ((Mob *)select->mob)->flags &= ~1;
        Mob_Play((Mob *)(int)((Mob *)select->mob), -1, 1, 0);
        select->step = 1;
        play_se(0, 0);
        break;
    case 1:
        if (((Mob *)select->mob)->flags & 2) {
            select->step = 0xA;
        }
        break;
    case 0xA: {
        int moved = 0;
        if ((unsigned char)(g_Pad.circlePressed == 0)) {
            int r = Select_GetSelectedAreaId(select);
            if (select->targetRow != select->row && r >= 0) {
                select->step = 0x14;
                ScreenFx_StartFade(0, 0xFF000000U, 0x10, 0);
                Sound_SetStreamVolume((int)g_Sound, 0, 0x10, 0x2A);
                play_se(3, 0);
            } else {
                play_se(7, 1);
            }
        } else if ((unsigned char)(g_Pad.crossPressed == 0)) {
            play_se(5, 0);
            Mob_Play((Mob *)(int)((Mob *)select->mob), -1, 2, 0);
            select->step = 0x1E;
        } else if (Pad_IsMenuRepeat((PadRepeat *)&g_Pad, 2)) {
            select->previousRow = select->row;
            select->row--;
            moved = 1;
        } else if (Pad_IsMenuRepeat((PadRepeat *)&g_Pad, 4)) {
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
        if (((Mob *)select->mob)->flags & 2) {
            GameState_Set(0);
            FieldUi_Enable();
            Task_SetEnabled((Task *)select, 0);
        }
        break;
    }
    Mob_Update(((Mob *)select->mob));
    RenderTask_UpdateAll((MobLayout *)(((Mob *)select->mob)->layout));
    Mob_UpdateParts((MobLayout *)(((Mob *)select->mob)->layout), 0, 0, 0);
    MenuIndicator_Update((Layout *)select->indicator);
    Select_UpdateLayout(select);
}

void Select_Dtor(Select *select, int f)
{
    if (select) {
        select->vtable = Select_vtable;
        Layout_Dtor((Layout *)select->indicator, 2);
        Task_Dtor((Task *)select, 0);
        if (f & 1)
            Mem_Free(select);
    }
}
