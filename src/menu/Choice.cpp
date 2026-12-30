#include "game/render_task.h"
#include "game/text_funcs.h"
#include "game/shop.h"
#include "game/pad_repeat.h"
#include "game/choice.h"
#include "game/choice_funcs.h"
#include "game/choice_globals.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/mob_layout.h"
#include "game/mob_part.h"
#include "game/pad_funcs.h"
#include "game/render_task_funcs.h"
#include "game/save.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/types.h"
#include "game/vec.h"

extern "C" {
extern const char *g_ChoiceFontParts[6];
extern const char *g_ChoiceBaseParts[1];
}

struct T;

void Choice_Open(void)
{
    if (!g_Choice) {
        T *r = 0;
        T *p = (T *)Mem_New(0x290);
        if (p) {
            Choice_Ctor((Choice *)p);
            r = p;
        }
        g_Choice = (Choice *)r;
        Choice_LoadAssets((Choice *)r);
    }
}

void Choice_Close(void)
{
    if (g_Choice == 0) {
        return;
    }
    Mob_Delete(g_Choice->mob);
    g_Choice->done = 0x1;
    g_Choice = 0;
}

void Choice_SetItem(int row, char *text, unsigned char disabled)
{
    if (g_Choice) {
        strcpy(g_Choice->text[row], text);
        g_Choice->disabled[row] = disabled;
    }
}

void Choice_Prepare(int rowCount)
{
    if (g_Choice != 0) {
        g_Choice->rowCount = rowCount;
        return;
    }
}

int Choice_ClearBg(void)
{
    if (g_Choice == 0) {
        return 0;
    }
    return g_Choice->row;
}

void Choice_Commit(int row)
{
    if (g_Choice == 0) {
        return;
    }
    Choice_SetupParts(g_Choice, row, row);
}

int Choice_IsDone(void)
{
    if (!(g_Choice == 0)) {
        return (g_Choice->flags & 0x1);
    }
    return 0x1;
}

int Choice_IsActive(void)
{
    if (g_Choice == 0) {
        return 0;
    }
    return ((unsigned int)(g_Choice->step ^ 0xA) < 1);
}

Choice *Choice_Ctor(Choice *choice)
{
    Task_Ctor((Task *)choice, 0);
    choice->vtable = Choice_vtable;
    Layout_Ctor(&choice->surface);
    choice->step = 0;
    choice->flags = 0;
    choice->row = 0;
    choice->rowCount = 6;
    memset(choice->text, 0, sizeof(choice->text));
    memset(choice->disabled, 0, sizeof(choice->disabled));
    return choice;
}

void Choice_Dtor(Choice *choice, int f)
{
    if (choice) {
        choice->vtable = Choice_vtable;
        Layout_Dtor(&choice->surface, 2);
        Task_Dtor((Task *)choice, 0);
        if (f & 1)
            Mem_Free(choice);
    }
}

void Choice_LoadAssets(Choice *choice)
{
    Mob *mob = Mob_CreateOrFail(1, LayoutRes_Get(0x41, 1), -1, 0, 0);
    choice->mob = mob;
    mob->packs[0] = 0x18;
    Task_AddChild(g_RootTask, (Task *)choice);
    Task_SetPriority((Task *)choice, 4);
    Task_SetEnabled((Task *)choice, 0);
}

void Choice_DrawAll(Choice *choice, int unused, int unused2, int unused3)
{
    int i;
    Mob_Draw((Script *)(int)(((struct Mob *)choice->mob)->layout), 0.0f, 0.0f, 0);
    for (i = 0; i < choice->rowCount; i++)
        Choice_Draw(choice, i);
    MenuIndicator_Draw(&choice->surface);
}

struct Model;

inline void tint(Choice *choice, LayoutColor color)
{
    for (int i = 0; i < choice->surface.partCount; i++) {
        Layout_SetPartAlpha(&choice->surface, i, color);
    }
}

void Choice_Update(Choice *card)
{
    Vec2A pos;
    Vec2A at;
    if ((*(void **)&g_GameState)) {
        return;
    }
    Choice_UpdateInput(card);
    Mob_Update(card->mob);
    RenderTask_UpdateAll((MobLayout *)card->mob->layout);
    Mob_UpdateParts((MobLayout *)card->mob->layout, 0, 0, 0);
    MenuIndicator_Update(&card->surface);
    int part = Mob_FindPart(card->mob->layout, "cursor");
    if (part == -1) {
        return;
    }
    LayoutColor color = Mob_GetPartColor(card->mob->layout, part);
    tint(card, color);
    Mob_GetPartPos(card->mob->layout, part, &pos);
    at.x = pos.x;
    at.y = pos.y;
    card->surface.pos = at;
}

void Choice_DrawTask(int choice, int x, int y, int alpha)
{
    Choice_DrawAll((Choice *)choice, x, y, alpha);
}

struct Lay {
    int f0;
    MobLayout *mob;
};

void Choice_Draw(Choice *choice, int row)
{
    if (row >= 0 && (unsigned int)row < 6) {
        int index = Mob_FindPart((Script *)(((Lay *)choice->mob)->mob), g_ChoiceFontParts[row]);
        if (index >= 0) {
            MobPart *part = &((MobPart *)((Lay *)choice->mob)->mob->parts)[index];
            float x = part->mtx[12], y = part->mtx[13];
            int color = part->color.word;
            if (((unsigned char *)choice + row)[0x280])
                color = (part->color.a << 24) | ((part->color.g >> 1) << 16) | ((part->color.g >> 1) << 8) |
                        (part->color.r >> 1);
            if (choice->row == row)
                color = (part->color.a << 24) | 0x48300D;
            Text_DrawFormatted(x, y + 8.0f, 1.0f, 1.0f, 15, -1, 4, 2, -1, 99, choice->text[row], 0, color, 0, 0x200000,
                0, part->priority, 0, 0);
        }
    }
}

void Choice_SetupParts(Choice *choice, int row, int unused)
{
    for (int slot = 0; slot < choice->rowCount; slot++) {
        int part = Mob_FindPart(choice->mob->layout, g_ChoiceBaseParts[slot]);
        if (part >= 0) {
            ((MobPart *)((MobLayout *)((Mob *)choice->mob)->layout)->parts)[part].flags =
                ((MobPart *)((MobLayout *)((Mob *)choice->mob)->layout)->parts)[part].flags & ~RENDER_TASK_NO_IMAGE;
        }
    }
    for (int slot = choice->rowCount; slot < 6; slot++) {
        int part = Mob_FindPart(choice->mob->layout, g_ChoiceBaseParts[slot]);
        if (part >= 0) {
            ((MobPart *)((MobLayout *)((Mob *)choice->mob)->layout)->parts)[part].flags |= RENDER_TASK_NO_IMAGE;
        }
    }
    int root = Mob_FindPart(choice->mob->layout, "bg_00");
    for (int slot = 0; slot < ((MobLayout *)((Mob *)choice->mob)->layout)->count; slot++) {
        if (root == slot) {
            continue;
        }
        Vec3A offset;
        offset.x = 0.0f;
        Vec3A *offsetPtr = &offset;
        offset.y = (float)(choice->rowCount * -21 / 2);
        offset.z = 0.0f;
        Mob_SetPartOffset(choice->mob->layout, slot, &offset);
    }
    choice->row = row;
    Choice_PositionCursor(choice);
    choice->step = 0;
    choice->flags &= ~1;
    Task_SetEnabled((Task *)choice, 1);
    MenuIndicator_Init(&choice->surface);
    Layout_SetPriority(&choice->surface, 0xC);
    Layout_SetLayer(&choice->surface, 0);
}

void Choice_PositionCursor(Choice *screen)
{
    Vec4 position;
    int part = Mob_FindPart(screen->mob->layout, "list_add");
    position.x = 0.0f;
    position.y = (float)screen->row * 21.0f - (float)(screen->rowCount * 21 / 2);
    position.z = 0.0f;
    if (part != -1)
        Mob_SetPartOffset(screen->mob->layout, part, &position);
    part = Mob_FindPart(screen->mob->layout, "answer");
    if (part != -1)
        Mob_SetPartOffset(screen->mob->layout, part, &position);
    part = Mob_FindPart(screen->mob->layout, "cursor");
    if (part != -1)
        Mob_SetPartOffset(screen->mob->layout, part, &position);
}

extern "C" {
extern PadRepeat g_Pad;
}

static inline bool Pad_Check(PadRepeat *padRepeat)
{
    return padRepeat->buttons[9].state == 0;
}

static inline void PlaySeB(int id, bool b)
{
    Sound_PlaySeIndex(g_Sound, id, b ? 1 : 0, 0, 0x7F, 0x40);
}

void Choice_UpdateInput(Choice *choice)
{
    switch (choice->step) {
    case 0:
        Mob_Play((Mob *)(int)((Mob *)choice->mob), -1, 3, 0);
        choice->step = 1;
        break;
    case 1:
        if (choice->mob->time == 0x700) {
            PlaySeB(0xF, false);
        }
        if (choice->mob->time >= (choice->rowCount << 8) + 0xF00 || (choice->mob->flags & MOB_ENDED)) {
            choice->step = 10;
        }
        break;
    case 10: {
        int moved = 0;
        if (Pad_Check(&g_Pad)) {
            if (choice->disabled[choice->row]) {
                PlaySeB(7, true);
            } else {
                choice->step = 0x14;
                PlaySeB(3, false);
                Mob_Play((Mob *)(int)((Mob *)choice->mob), -1, 4, 0);
            }
        } else if (Pad_IsMenuRepeat(&g_Pad, 2) && choice->rowCount >= 2) {
            choice->row--;
            if (choice->row < 0) {
                choice->row = choice->rowCount - 1;
            }
            moved = 1;
        } else if (Pad_IsMenuRepeat(&g_Pad, 4) && choice->rowCount >= 2) {
            choice->row++;
            if (choice->row >= choice->rowCount) {
                choice->row = 0;
            }
            moved = 1;
        }
        if (moved) {
            Choice_PositionCursor(choice);
            PlaySeB(2, true);
        }
        break;
    }
    case 0x14:
        if (choice->mob->flags & MOB_ENDED) {
            choice->flags |= 1;
            Task_SetEnabled((Task *)choice, 0);
            MenuIndicator_Release(&choice->surface);
        }
        break;
    }
}
