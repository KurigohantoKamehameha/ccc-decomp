#include "game/day_result.h"
#include "game/asset_selection.h"
#include "game/camera_globals.h"
#include "game/day_funcs.h"
#include "game/day_result_funcs.h"
#include "game/day_result_globals.h"
#include "game/file_buf_funcs.h"
#include "game/item_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_mob_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/mob_layout.h"
#include "game/mob_part.h"
#include "game/number_funcs.h"
#include "game/panel_surface.h"
#include "game/res_table_funcs.h"
#include "game/se_funcs.h"
#include "game/sg_entry_funcs.h"
#include "game/sg_list_funcs.h"
#include "game/sg_pack_funcs.h"
#include "game/surface_funcs.h"
#include "game/task.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/var_funcs.h"
#include "game/vec.h"

extern "C" {
extern const char *g_DayResultCompleteParts[2];
extern int g_DayResultCharaPart;
}

struct C : Task {
    int mob;
};

void DayResult_Unload(void)
{
    if (g_DayResult) {
        SgPack_Release();
        LayoutRes_Unload(0x36);
        TexBank_Free(0x11B);
        ResTable_Remove(0x17);
        Mob_Delete(g_DayResult->mob);
        delete ((C *)g_DayResult);
        g_DayResult = 0;
    }
}

void DayResult_Finish(void)
{
    if (g_DayResult) {
        Task_SetEnabled((Task *)g_DayResult, 1);
        DayResult_SetState(g_DayResult, 1);
        g_DayResult->animFlags &= ~3;
    }
}

int DayResult_GetState(void)
{
    if (g_DayResult == 0) {
        return 0;
    }
    return (g_DayResult->animFlags & 0x3);
}

DayResult *DayResult_Ctor(DayResult *result)
{
    Task_Ctor((Task *)result, 0);
    result->vtable = DayResult_vtable;
    Surface_Ctor(&result->surface);
    FileBuf_Ctor((FileRef *)&result->file);
    result->animFlags = 0;
    result->activeState = 0;
    result->state = 0;
    result->fB4 = 0;
    result->nextState = -1;
    result->step = 0;
    Surface_SetResource(&result->surface, -1);
    result->surface.layer = 1;
    result->surface.priority = 0xE;
    result->surface.enabled = 1;
    result->surface.flags |= g_SurfaceAdditive;
    return result;
}

void DayResult_Dtor(DayResult *dayResult, int mode)
{
    if (dayResult) {
        dayResult->vtable = DayResult_vtable;
        FileBuf_Release((FileBuffer *)((char *)dayResult + 0xB8));
        FileBuf_Dtor((int)((char *)dayResult + 0xB8), 2);
        Surface_Dtor((Surface *)((char *)dayResult + 0x50), 2);
        Task_Dtor((Task *)dayResult, 0);
        if (mode & 1)
            Mem_Free(dayResult);
    }
}

void DayResult_UpdateAnimation(DayResult *dayResult)
{
    int frame;
    switch (dayResult->state) {
    case 0:
        Mob_Play((Mob *)(int)(dayResult->mob), -1, 0, 0);
        dayResult->state = 10;
        break;
    case 10:
        frame = dayResult->mob->time / 256;
        if (frame == 0x23 || frame == 0x7D)
            Se_Play(0x21B);
        if (dayResult->mob->flags & MOB_ENDED)
            dayResult->state = 20;
        break;
    case 20:
        if (dayResult->mob->flags & MOB_ENDED) {
            if (Day_GetRound() == -1) {
                dayResult->animFlags |= 2;
                Task_SetEnabled((Task *)dayResult, 0);
                dayResult->state = 21;
            } else {
                DayResult_SetState(dayResult, 2);
            }
        }
        break;
    case 21:
        break;
    }
    SgPack_Update();
}

void DayResult_DrawStats(DayResult *dayResult)
{
    int v;
    v = DayResult_GetStatColor(dayResult, 0x34);
    DayResult_DrawTextAtPart(dayResult, dayResult->mob, 0, 0, "shar_no_01_00", Var_Get(0x34), v);
    v = DayResult_GetStatColor(dayResult, 0x35);
    DayResult_DrawTextAtPart(dayResult, dayResult->mob, 0, 0, "shar_no_01_01", Var_Get(0x35), v);
    v = DayResult_GetStatColor(dayResult, 0x32);
    DayResult_DrawTextAtPart(dayResult, dayResult->mob, 0, 0, "shar_no_01_02", Var_Get(0x32), v);
    v = DayResult_GetStatColor(dayResult, 0x33);
    DayResult_DrawTextAtPart(dayResult, dayResult->mob, 0, 0, "shar_no_01_03", Var_Get(0x33), v);
}

void DayResult_UpdateClose(DayResult *dayResult)
{
    switch (dayResult->state) {
    case 0:
        dayResult->state = 10;
        break;
    case 10:
        Task_SetEnabled((Task *)dayResult, 0);
        dayResult->animFlags |= 1;
        break;
    }
}

typedef struct E {
    int a;
    int b;
} E;

typedef struct T {
    char p[0x2C];
    E e[8];
} T;

void DayResult_SetNumberDigits(DayResult *dayResult)
{
    char text[16];
    int round = Day_GetRound();
    int index;
    index = 0;
    if (round >= index) {
        index = round;
        if (7 < index)
            index = 7;
    }
    sprintf(&text[8], "%02d", ((T *)g_CameraParams)->e[index].a);
    index = Mob_FindPart(dayResult->mob->layout, "shar_no_05_01");
    if (index != -1) {
        Mob_SetPartFrame(dayResult->mob->layout, index, 0x134);
        Mob_SetPartImage(dayResult->mob->layout, index, 0, text[8] + 0x133FFFE);
    }
    index = Mob_FindPart(dayResult->mob->layout, "shar_no_05_00");
    if (index != -1) {
        Mob_SetPartFrame(dayResult->mob->layout, index, 0x134);
        Mob_SetPartImage(dayResult->mob->layout, index, 0, text[9] + 0x133FFFE);
    }
}

unsigned int DayResult_GetStatColor(DayResult *dayResult, int varId)
{
    unsigned int color = 0xFFFFFFFF;
    switch (varId) {
    case 0x32:
        if (Var_Get(0x32) == 100)
            color = 0xFF8CFFFF;
        else
            color = Var_Get(0x32) ? 0xFFFFFFFF : 0xFF969696;
        break;
    case 0x33:
        if (Var_Get(0x33) == 100)
            color = 0xFF8CFFFF;
        else
            color = Var_Get(0x33) ? 0xFFFFFFFF : 0xFF969696;
        break;
    case 0x34:
        if (Var_Get(0x34) == 100)
            color = 0xFF8CFFFF;
        else
            color = Var_Get(0x34) ? 0xFFFFFFFF : 0xFF969696;
        break;
    case 0x35:
        if (Var_Get(0x35) == 100)
            color = 0xFF8CFFFF;
        else
            color = Var_Get(0x35) ? 0xFFFFFFFF : 0xFF969696;
        break;
    }
    return color;
}

void DayResult_SetState(DayResult *dayResult, int nextState)
{
    dayResult->nextState = nextState;
    dayResult->step = 0;
    dayResult->state = 0;
}

typedef struct O {
    int a;
    MobLayout *mdl;
} O;

void DayResult_DrawTextAtPart(DayResult *dayResult, void *mobArg, int x, int y, const char *name, int value, int rgb)
{
    void *unused = dayResult;
    O *mob = (O *)mobArg;
    int index = Mob_FindPart((Script *)mob->mdl, name);
    MobPart *part;
    Vec4 pos;
    if (index == -1)
        return;
    part = &(mob->mdl->parts)[index];
    pos.x = part->baseX + x + 8.0f;
    pos.y = part->baseY + y - 2.0f;
    Number_Draw(&pos, value, 1, 1,
        (part->color.rgba[3] << 24) | (((rgb >> 16) & 0xFF) << 16) | (((rgb >> 8) & 0xFF) << 8) | (rgb & 0xFF), 0,
        part->priority);
}

int DayResult_GetCharaFaces(DayResult *dayResult, int *first, int *second)
{
    Day_GetRound();
    int found = 0;
    if (first)
        *first = -1;
    if (second)
        *second = -1;
    return found;
}

void DayResult_SetCharaFaces(DayResult *dayResult)
{
    int leftFace = -1;
    int rightFace = -1;
    int part;
    DayResult_GetCharaFaces(dayResult, &leftFace, &rightFace);
    if (leftFace != -1) {
        part = Mob_FindPart((Script *)(int)(dayResult->mob->layout), g_DayResultFaceParts[1]);
        if (part != -1)
            Mob_SetPartImage((Script *)(int)(dayResult->mob->layout), part, 0, leftFace);
    }
    if (rightFace != -1) {
        part = Mob_FindPart((Script *)(int)(dayResult->mob->layout), g_DayResultFaceParts[0]);
        if (part != -1)
            Mob_SetPartImage((Script *)(int)(dayResult->mob->layout), part, 0, rightFace);
    }
}

inline void SetPartImage(DayResult *dayResult, const char *part, int image)
{
    Layout_SetMobPartImage((Layout *)&dayResult->mob, LayoutMob_FindPart(dayResult->mob, part), image);
}

static inline void CreateResultMob(DayResult *dayResult)
{
    int i, part;
    FileBuf_Load((FileRef *)&dayResult->file, (int)"interface/dayresult/d_result.bin");
    dayResult->mob = ((Mob_CreateOrFail(1, LayoutRes_Get(0x36, 1), -1, 0, 0)));
    ((Mob *)(dayResult->mob)->packs)->flags = 0x17;
    Task_AddChild(g_RootTask, (Task *)dayResult);
    Task_SetPriority((Task *)dayResult, 7);
    part = Mob_FindPart(dayResult->mob->layout, "shar_32x32");
    if (part != -1) {
        Mob_SetPartFrame(dayResult->mob->layout, part, 0x134);
        Mob_SetPartImage(dayResult->mob->layout, part, 0, 0x134000C);
    }
    for (i = 0; i < 2; i++) {
        part = Mob_FindPart(dayResult->mob->layout, g_DayResultFaceParts[i]);
        if (part != -1)
            Mob_SetPartImage(dayResult->mob->layout, part, 0, -1);
    }
    DayResult_SetCharaFaces(dayResult);
    DayResult_SetNumberDigits(dayResult);
}

#define FLOOR_ROW(id, image, title, from, to)                                                                          \
    case id:                                                                                                           \
        floorImage = image;                                                                                            \
        titleImage = title;                                                                                            \
        nextFrom = from;                                                                                               \
        nextTo = to;                                                                                                   \
        break;
#define NAME_ROW(id, image)                                                                                            \
    case id:                                                                                                           \
        nameImage = image;                                                                                             \
        break;
#define LEVEL_ROW(id, image, next)                                                                                     \
    case id:                                                                                                           \
        levelImage = image;                                                                                            \
        nextLevelImage = next;                                                                                         \
        break;

void DayResult_SetupMob(DayResult *dayResult)
{
    CreateResultMob(dayResult);
    AssetSelection floor = SgList_GetCurrent();
    int floorImage = -1, nextFrom = -1, nextTo = -1, titleImage = -1;
    switch (floor.value) {
        FLOOR_ROW(-1, 0x11B0001, 0x11B0033, 0x11B001B, 0x11B001C)
        FLOOR_ROW(-2, 0x11B0002, 0x11B0033, 0x11B001C, 0x11B001D)
        FLOOR_ROW(-3, 0x11B0003, 0x11B0033, 0x11B001D, 0x11B001E)
        FLOOR_ROW(-4, 0x11B0004, 0x11B0033, 0x11B001E, 0x11B001F)
        FLOOR_ROW(-5, 0x11B0005, 0x11B0033, 0x11B001F, 0x11B0020)
        FLOOR_ROW(-6, 0x11B0006, 0x11B0033, 0x11B0020, 0x11B0021)
        FLOOR_ROW(-7, 0x11B0007, 0x11B0033, 0x11B0021, 0x11B0022)
        FLOOR_ROW(-8, 0x11B0008, 0x11B0033, 0x11B0022, 0x11B0023)
        FLOOR_ROW(-9, 0x11B0009, 0x11B0033, 0x11B0023, 0x11B0024)
        FLOOR_ROW(-10, 0x11B000A, 0x11B0033, 0x11B0024, 0x11B0025)
        FLOOR_ROW(-11, 0x11B000B, 0x11B0033, 0x11B0025, 0x11B0026)
        FLOOR_ROW(-12, 0x11B000C, 0x11B0033, 0x11B0026, 0x11B0027)
        FLOOR_ROW(-13, 0x11B000D, 0x11B0033, 0x11B0027, 0x11B0028)
        FLOOR_ROW(-14, 0x11B000E, 0x11B0033, 0x11B0028, 0x11B0029)
    case -15:
        titleImage = 0x11B0034;
        nextFrom = 0x11B0029;
        nextTo = 0x11B002A;
        break;
        FLOOR_ROW(-16, 0x11B0010, 0x11B0033, 0x11B002A, 0x11B002B)
        FLOOR_ROW(-17, 0x11B0011, 0x11B0033, 0x11B002B, 0x11B002C)
        FLOOR_ROW(-18, 0x11B0012, 0x11B0033, 0x11B002C, 0x11B002D)
    case -19:
        titleImage = 0x11B0035;
        break;
    }
    SetPartImage(dayResult, "fl_01", floorImage);
    SetPartImage(dayResult, "ttl_00", titleImage);
    SetPartImage(dayResult, "next_01", nextFrom);
    SetPartImage(dayResult, "next_02", nextTo);
    int nameImage = -1;
    switch (floor.group) {
        NAME_ROW(0, 0x11B0013)
        NAME_ROW(1, 0x11B0014)
        NAME_ROW(2, 0x11B0015)
        NAME_ROW(3, 0x11B0016)
        NAME_ROW(4, 0x11B0017)
        NAME_ROW(5, 0x11B0018)
        NAME_ROW(7, 0x11B0019)
    case 8:
        break;
    }
    SetPartImage(dayResult, "name", nameImage);
    int levelImage = -1, nextLevelImage = -1;
    switch (floor.level) {
        LEVEL_ROW(1, 0x11B002E, 0x11B002F)
        LEVEL_ROW(2, 0x11B002F, 0x11B0030)
        LEVEL_ROW(3, 0x11B0030, 0x11B0031)
    }
    SetPartImage(dayResult, "sg_00", levelImage);
    SetPartImage(dayResult, "sg_01", nextLevelImage);
    SgEntry_Dtor(&floor, 2);
}

#undef FLOOR_ROW
#undef NAME_ROW
#undef LEVEL_ROW

void DayResult_Update(DayResult *dayResult)
{
    if (dayResult->step) {
        dayResult->step--;
        return;
    }
    if (dayResult->nextState != -1) {
        dayResult->activeState = dayResult->nextState;
        dayResult->nextState = -1;
    }
    switch (dayResult->activeState) {
    case 1:
        DayResult_UpdateAnimation(dayResult);
        break;
    case 2:
        DayResult_UpdateClose(dayResult);
        break;
    }
    Mob_Update(dayResult->mob);
    Mob_UpdateParts((MobLayout *)(dayResult->mob->layout), 0, 0, 0);
    for (int i = 0; i < 2; i++) {
        int part = Mob_FindPart(dayResult->mob->layout, g_DayResultCompleteParts[i]);
        if (part != -1) {
            LayoutColor color;
            color = Mob_GetPartColor(dayResult->mob->layout, part);
            if (Item_HasRoundItem(i)) {
                color.rgba[0] = 0xFF;
                color.rgba[1] = 0xFF;
                color.rgba[2] = 0x8C;
            } else {
                color.rgba[0] = 0x96;
                color.rgba[1] = 0x96;
                color.rgba[2] = 0x96;
            }
            Mob_SetPartColor(dayResult->mob->layout, part, color);
        }
    }
    {
        int rgb = DayResult_GetStatColor(dayResult, 0x34);
        int part = Mob_FindPart(dayResult->mob->layout, "day_percent_00");
        if (part != -1) {
            LayoutColor color;
            color = Mob_GetPartColor(dayResult->mob->layout, part);
            color.rgba[0] = rgb & 0xFF;
            color.rgba[1] = (rgb >> 8) & 0xFF;
            color.rgba[2] = (rgb >> 16) & 0xFF;
            Mob_SetPartColor(dayResult->mob->layout, part, color);
        }
    }
    {
        int rgb = DayResult_GetStatColor(dayResult, 0x35);
        int part = Mob_FindPart(dayResult->mob->layout, "day_percent_01");
        if (part != -1) {
            LayoutColor color;
            color = Mob_GetPartColor(dayResult->mob->layout, part);
            color.rgba[0] = rgb & 0xFF;
            color.rgba[1] = (rgb >> 8) & 0xFF;
            color.rgba[2] = (rgb >> 16) & 0xFF;
            Mob_SetPartColor(dayResult->mob->layout, part, color);
        }
    }
    {
        int rgb = DayResult_GetStatColor(dayResult, 0x32);
        int part = Mob_FindPart(dayResult->mob->layout, "day_percent_02");
        if (part != -1) {
            LayoutColor color;
            color = Mob_GetPartColor(dayResult->mob->layout, part);
            color.rgba[0] = rgb & 0xFF;
            color.rgba[1] = (rgb >> 8) & 0xFF;
            color.rgba[2] = (rgb >> 16) & 0xFF;
            Mob_SetPartColor(dayResult->mob->layout, part, color);
        }
    }
    {
        int rgb = DayResult_GetStatColor(dayResult, 0x33);
        int part = Mob_FindPart(dayResult->mob->layout, "day_percent_03");
        if (part != -1) {
            LayoutColor color;
            color = Mob_GetPartColor(dayResult->mob->layout, part);
            color.rgba[0] = rgb & 0xFF;
            color.rgba[1] = (rgb >> 8) & 0xFF;
            color.rgba[2] = (rgb >> 16) & 0xFF;
            Mob_SetPartColor(dayResult->mob->layout, part, color);
        }
    }
    if (DayResult_GetCharaFaces(dayResult, 0, 0)) {
        int part = Mob_FindPart(dayResult->mob->layout, (*g_DayResultFaceParts));
        if (part != -1) {
            LayoutColor color;
            color = Mob_GetPartColor(dayResult->mob->layout, part);
            color.rgba[0] = 0xFF;
            color.rgba[1] = 0xFF;
            color.rgba[2] = 0x8C;
            Mob_SetPartColor(dayResult->mob->layout, part, color);
        }
    }
}

void DayResult_Draw(DayResult *dayResult)
{
    if (SgPack_IsLoaded()) {
        Surface_SetResource(&dayResult->surface, SgPack_GetImage());
        Vec2W pos;
        LayoutMob_GetPartPosNamed(dayResult->mob, g_DayResultCharaPart, (Vec4 *)&pos);
        pos.x -= 136.0f;
        (*(Vec2W *)&dayResult->surface) = pos;
        LayoutColor partColor = LayoutMob_GetPartColorNamed(dayResult->mob, (const char *)g_DayResultCharaPart);
        int oldColor = dayResult->surface.color;
        dayResult->surface.color = ((((int)partColor.word >> 24) & 0xFF) << 24) | (((oldColor >> 16) & 0xFF) << 16) |
                                   (((oldColor >> 8) & 0xFF) << 8) | (oldColor & 0xFF);
        Surface_Draw(&dayResult->surface);
    }
    Mob_Draw(dayResult->mob->layout, 0.0f, 0.0f, 0);
    if (dayResult->activeState > 0 && dayResult->activeState < 2) {
        DayResult_DrawStats(dayResult);
    }
}
