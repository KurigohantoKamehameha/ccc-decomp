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
    if (((C *)g_DayResult)) {
        SgPack_Release();
        LayoutRes_Unload(0x36);
        TexBank_Free(0x11B);
        ResTable_Remove(0x17);
        Mob_Delete((Mob *)((C *)g_DayResult)->mob);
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

void DayResult_Dtor(DayResult *dayResult, int f)
{
    if (dayResult) {
        dayResult->vtable = (void *)DayResult_vtable;
        FileBuf_Release((FileBuffer *)((char *)dayResult + 0xB8));
        FileBuf_Dtor((int)((char *)dayResult + 0xB8), 2);
        Surface_Dtor((Surface *)((char *)dayResult + 0x50), 2);
        Task_Dtor((Task *)dayResult, 0);
        if (f & 1)
            Mem_Free(dayResult);
    }
}

void DayResult_UpdateAnimation(DayResult *dayResult)
{
    int id;
    switch (dayResult->state) {
    case 0:
        Mob_Play((Mob *)(int)(dayResult->mob), -1, 0, 0);
        dayResult->state = 10;
        break;
    case 10:
        id = dayResult->mob->time / 256;
        if (id == 0x23 || id == 0x7D)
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
    char buf[16];
    int n = Day_GetRound();
    int i;
    i = 0;
    if (n >= i) {
        i = n;
        if (7 < i)
            i = 7;
    }
    sprintf(&buf[8], "%02d", ((T *)g_CameraParams)->e[i].a);
    i = Mob_FindPart(dayResult->mob->layout, "shar_no_05_01");
    if (i != -1) {
        Mob_SetPartFrame(dayResult->mob->layout, i, 0x134);
        Mob_SetPartImage(dayResult->mob->layout, i, 0, buf[8] + 0x133FFFE);
    }
    i = Mob_FindPart(dayResult->mob->layout, "shar_no_05_00");
    if (i != -1) {
        Mob_SetPartFrame(dayResult->mob->layout, i, 0x134);
        Mob_SetPartImage(dayResult->mob->layout, i, 0, buf[9] + 0x133FFFE);
    }
}

unsigned int DayResult_GetStatColor(DayResult *dayResult, int p1)
{
    unsigned int r = 0xFFFFFFFF;
    switch (p1) {
    case 0x32:
        if (Var_Get(0x32) == 100)
            r = 0xFF8CFFFF;
        else
            r = Var_Get(0x32) ? 0xFFFFFFFF : 0xFF969696;
        break;
    case 0x33:
        if (Var_Get(0x33) == 100)
            r = 0xFF8CFFFF;
        else
            r = Var_Get(0x33) ? 0xFFFFFFFF : 0xFF969696;
        break;
    case 0x34:
        if (Var_Get(0x34) == 100)
            r = 0xFF8CFFFF;
        else
            r = Var_Get(0x34) ? 0xFFFFFFFF : 0xFF969696;
        break;
    case 0x35:
        if (Var_Get(0x35) == 100)
            r = 0xFF8CFFFF;
        else
            r = Var_Get(0x35) ? 0xFFFFFFFF : 0xFF969696;
        break;
    }
    return r;
}

void DayResult_SetState(DayResult *dayResult, int p1)
{
    dayResult->nextState = p1;
    dayResult->step = 0;
    dayResult->state = 0;
}

typedef struct O {
    int a;
    MobLayout *mdl;
} O;

void DayResult_DrawTextAtPart(DayResult *dayResult, void *oArg, int x, int y, const char *name, int s, int c)
{
    void *u = (void *)dayResult;
    O *o = (O *)oArg;
    int i = Mob_FindPart((Script *)o->mdl, name);
    MobPart *it;
    Vec4 p;
    if (i == -1)
        return;
    it = &((MobPart *)o->mdl->parts)[i];
    p.x = it->baseX + x + 8.0f;
    p.y = it->baseY + y - 2.0f;
    Number_Draw(&p, s, 1, 1,
        (it->color.rgba[3] << 24) | (((c >> 16) & 0xFF) << 16) | (((c >> 8) & 0xFF) << 8) | (c & 0xFF), 0,
        it->priority);
}

unsigned int DayResult_GetCharaFaces(DayResult *dayResult, unsigned int *param_2, unsigned int *param_3)
{
    int new_var;
    Day_GetRound();
    new_var = 0;
    if (param_2 != (unsigned int *)0x0) {
        *param_2 = 0xffffffff;
    }
    if (param_3 != (unsigned int *)0x0) {
        *param_3 = 0xffffffff;
    }
    return new_var;
}

void DayResult_SetCharaFaces(DayResult *dayResult)
{
    int a = -1;
    int b = -1;
    int p;
    DayResult_GetCharaFaces(dayResult, (unsigned int *)&a, (unsigned int *)&b);
    if (a != -1) {
        p = Mob_FindPart((Script *)(int)(dayResult->mob->layout), g_DayResultFaceParts[1]);
        if (p != -1)
            Mob_SetPartImage((Script *)(int)(dayResult->mob->layout), p, 0, a);
    }
    if (b != -1) {
        p = Mob_FindPart((Script *)(int)(dayResult->mob->layout), g_DayResultFaceParts[0]);
        if (p != -1)
            Mob_SetPartImage((Script *)(int)(dayResult->mob->layout), p, 0, b);
    }
}

inline void Set(DayResult *dayResult, const char *n, int v)
{
    Layout_SetMobPartImage((Layout *)(&dayResult->mob), LayoutMob_FindPart((dayResult->mob), n), v);
}

static inline void CreateResultMob(DayResult *dayResult)
{
    int i, p;
    FileBuf_Load((FileRef *)&dayResult->file, (int)"interface/dayresult/d_result.bin");
    dayResult->mob = (Mob *)((void *)(Mob_CreateOrFail(1, LayoutRes_Get(0x36, 1), -1, 0, 0)));
    ((Mob *)(dayResult->mob)->packs)->flags = 0x17;
    Task_AddChild(g_RootTask, (Task *)dayResult);
    Task_SetPriority((Task *)dayResult, 7);
    p = Mob_FindPart(dayResult->mob->layout, "shar_32x32");
    if (p != -1) {
        Mob_SetPartFrame(dayResult->mob->layout, p, 0x134);
        Mob_SetPartImage(dayResult->mob->layout, p, 0, 0x134000C);
    }
    for (i = 0; i < 2; i++) {
        p = Mob_FindPart(dayResult->mob->layout, g_DayResultFaceParts[i]);
        if (p != -1)
            Mob_SetPartImage(dayResult->mob->layout, p, 0, -1);
    }
    DayResult_SetCharaFaces(dayResult);
    DayResult_SetNumberDigits(dayResult);
}

void DayResult_SetupMob(DayResult *dayResult)
{
    CreateResultMob(dayResult);
    AssetSelection s = SgList_GetCurrent();
    int a = -1, b = -1, c = -1, d = -1;
    switch (s.value) {
    case -1:
        a = 0x11B0001;
        d = 0x11B0033;
        b = 0x11B001B;
        c = 0x11B001C;
        break;
    case -2:
        a = 0x11B0002;
        d = 0x11B0033;
        b = 0x11B001C;
        c = 0x11B001D;
        break;
    case -3:
        a = 0x11B0003;
        d = 0x11B0033;
        b = 0x11B001D;
        c = 0x11B001E;
        break;
    case -4:
        a = 0x11B0004;
        d = 0x11B0033;
        b = 0x11B001E;
        c = 0x11B001F;
        break;
    case -5:
        a = 0x11B0005;
        d = 0x11B0033;
        b = 0x11B001F;
        c = 0x11B0020;
        break;
    case -6:
        a = 0x11B0006;
        d = 0x11B0033;
        b = 0x11B0020;
        c = 0x11B0021;
        break;
    case -7:
        a = 0x11B0007;
        d = 0x11B0033;
        b = 0x11B0021;
        c = 0x11B0022;
        break;
    case -8:
        a = 0x11B0008;
        d = 0x11B0033;
        b = 0x11B0022;
        c = 0x11B0023;
        break;
    case -9:
        a = 0x11B0009;
        d = 0x11B0033;
        b = 0x11B0023;
        c = 0x11B0024;
        break;
    case -10:
        a = 0x11B000A;
        d = 0x11B0033;
        b = 0x11B0024;
        c = 0x11B0025;
        break;
    case -11:
        a = 0x11B000B;
        d = 0x11B0033;
        b = 0x11B0025;
        c = 0x11B0026;
        break;
    case -12:
        a = 0x11B000C;
        d = 0x11B0033;
        b = 0x11B0026;
        c = 0x11B0027;
        break;
    case -13:
        a = 0x11B000D;
        d = 0x11B0033;
        b = 0x11B0027;
        c = 0x11B0028;
        break;
    case -14:
        a = 0x11B000E;
        d = 0x11B0033;
        b = 0x11B0028;
        c = 0x11B0029;
        break;
    case -15:
        d = 0x11B0034;
        b = 0x11B0029;
        c = 0x11B002A;
        break;
    case -16:
        a = 0x11B0010;
        d = 0x11B0033;
        b = 0x11B002A;
        c = 0x11B002B;
        break;
    case -17:
        a = 0x11B0011;
        d = 0x11B0033;
        b = 0x11B002B;
        c = 0x11B002C;
        break;
    case -18:
        a = 0x11B0012;
        d = 0x11B0033;
        b = 0x11B002C;
        c = 0x11B002D;
        break;
    case -19:
        d = 0x11B0035;
        break;
    }
    Set(dayResult, "fl_01", a);
    Set(dayResult, "ttl_00", d);
    Set(dayResult, "next_01", b);
    Set(dayResult, "next_02", c);
    int e = -1;
    switch (s.group) {
    case 0:
        e = 0x11B0013;
        break;
    case 1:
        e = 0x11B0014;
        break;
    case 2:
        e = 0x11B0015;
        break;
    case 3:
        e = 0x11B0016;
        break;
    case 4:
        e = 0x11B0017;
        break;
    case 5:
        e = 0x11B0018;
        break;
    case 7:
        e = 0x11B0019;
        break;
    case 8:
        break;
    }
    Set(dayResult, "name", e);
    int g = -1, f = -1;
    switch (s.level) {
    case 1:
        g = 0x11B002E;
        f = 0x11B002F;
        break;
    case 2:
        g = 0x11B002F;
        f = 0x11B0030;
        break;
    case 3:
        g = 0x11B0030;
        f = 0x11B0031;
        break;
    }
    Set(dayResult, "sg_00", g);
    Set(dayResult, "sg_01", f);
    SgEntry_Dtor(&s, 2);
}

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
    Mob_Update((dayResult->mob));
    Mob_UpdateParts((MobLayout *)(dayResult->mob->layout), 0, 0, 0);
    for (int i = 0; i < 2; i++) {
        int p = Mob_FindPart((Script *)(MobLayout *)(dayResult->mob->layout), g_DayResultCompleteParts[i]);
        if (p != -1) {
            LayoutColor c;
            c = Mob_GetPartColor(dayResult->mob->layout, p);
            if (Item_HasRoundItem(i)) {
                c.rgba[0] = 0xFF;
                c.rgba[1] = 0xFF;
                c.rgba[2] = 0x8C;
            } else {
                c.rgba[0] = 0x96;
                c.rgba[1] = 0x96;
                c.rgba[2] = 0x96;
            }
            Mob_SetPartColor(dayResult->mob->layout, p, c);
        }
    }
    {
        int col = DayResult_GetStatColor(dayResult, 0x34);
        int p = Mob_FindPart((Script *)(MobLayout *)(dayResult->mob->layout), "day_percent_00");
        if (p != -1) {
            LayoutColor c;
            c = Mob_GetPartColor(dayResult->mob->layout, p);
            c.rgba[0] = col & 0xFF;
            c.rgba[1] = (col >> 8) & 0xFF;
            c.rgba[2] = (col >> 16) & 0xFF;
            Mob_SetPartColor(dayResult->mob->layout, p, c);
        }
    }
    {
        int col = DayResult_GetStatColor(dayResult, 0x35);
        int p = Mob_FindPart((Script *)(MobLayout *)(dayResult->mob->layout), "day_percent_01");
        if (p != -1) {
            LayoutColor c;
            c = Mob_GetPartColor(dayResult->mob->layout, p);
            c.rgba[0] = col & 0xFF;
            c.rgba[1] = (col >> 8) & 0xFF;
            c.rgba[2] = (col >> 16) & 0xFF;
            Mob_SetPartColor(dayResult->mob->layout, p, c);
        }
    }
    {
        int col = DayResult_GetStatColor(dayResult, 0x32);
        int p = Mob_FindPart((Script *)(MobLayout *)(dayResult->mob->layout), "day_percent_02");
        if (p != -1) {
            LayoutColor c;
            c = Mob_GetPartColor(dayResult->mob->layout, p);
            c.rgba[0] = col & 0xFF;
            c.rgba[1] = (col >> 8) & 0xFF;
            c.rgba[2] = (col >> 16) & 0xFF;
            Mob_SetPartColor(dayResult->mob->layout, p, c);
        }
    }
    {
        int col = DayResult_GetStatColor(dayResult, 0x33);
        int p = Mob_FindPart((Script *)(MobLayout *)(dayResult->mob->layout), "day_percent_03");
        if (p != -1) {
            LayoutColor c;
            c = Mob_GetPartColor(dayResult->mob->layout, p);
            c.rgba[0] = col & 0xFF;
            c.rgba[1] = (col >> 8) & 0xFF;
            c.rgba[2] = (col >> 16) & 0xFF;
            Mob_SetPartColor(dayResult->mob->layout, p, c);
        }
    }
    if (DayResult_GetCharaFaces(dayResult, 0, 0)) {
        int p = Mob_FindPart((Script *)(MobLayout *)(dayResult->mob->layout), (*(const char **)g_DayResultFaceParts));
        if (p != -1) {
            LayoutColor c;
            c = Mob_GetPartColor(dayResult->mob->layout, p);
            c.rgba[0] = 0xFF;
            c.rgba[1] = 0xFF;
            c.rgba[2] = 0x8C;
            Mob_SetPartColor(dayResult->mob->layout, p, c);
        }
    }
}

void DayResult_Draw(void *o)
{
    if (SgPack_IsLoaded()) {
        Surface_SetResource((Surface *)(&(*(Surface *)&((DayResult *)o)->surface)), SgPack_GetImage());
        Vec2W v;
        LayoutMob_GetPartPosNamed(((DayResult *)o)->mob, g_DayResultCharaPart, (Vec4 *)&v);
        v.x -= 136.0f;
        (*(Vec2W *)&((DayResult *)o)->surface) = v;
        LayoutColor c = LayoutMob_GetPartColorNamed(((DayResult *)o)->mob, (const char *)g_DayResultCharaPart);
        int cur = ((DayResult *)o)->surface.color;
        ((DayResult *)o)->surface.color = ((((int)c.word >> 24) & 0xFF) << 24) | (((cur >> 16) & 0xFF) << 16) |
                                          (((cur >> 8) & 0xFF) << 8) | (cur & 0xFF);
        Surface_Draw((Surface *)(&(*(Surface *)&((DayResult *)o)->surface)));
    }
    Mob_Draw((Script *)((void *)((DayResult *)o)->mob->layout), 0.0f, 0.0f, 0);
    if (((DayResult *)o)->activeState > 0 && ((DayResult *)o)->activeState < 2) {
        DayResult_DrawStats(((DayResult *)o));
    }
}
