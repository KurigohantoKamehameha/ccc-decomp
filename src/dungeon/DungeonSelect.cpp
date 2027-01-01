#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
#include "game/dispatch.h"
#include "game/select_globals.h"
#include "game/select_funcs.h"
#include "game/mob_funcs.h"
#include "game/dungeon_select.h"
#include "game/color.h"
#include "game/dungeon_select_funcs.h"
#include "game/dungeon_select_globals.h"
#include "game/dungeon_select_state_funcs.h"
#include "game/fade_rect_funcs.h"
#include "game/field_funcs.h"
#include "game/field_ui_funcs.h"
#include "game/file_funcs.h"
#include "game/flag_funcs.h"
#include "game/game_flags.h"
#include "game/game_globals.h"
#include "game/game_state_funcs.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/menu_indicator_funcs.h"
#include "game/menu_input_funcs.h"
#include "game/mob.h"
#include "game/named_id.h"
#include "game/pak_funcs.h"
#include "game/popup_dialog_funcs.h"
#include "game/res_table_funcs.h"
#include "game/save.h"
#include "game/screen_state.h"
#include "game/se_funcs.h"
#include "game/selection_parts.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/story_vars.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/text_funcs.h"
#include "game/var_funcs.h"
#include "game/vec.h"

#ifdef CCC_PORT
#include "../../port/compat/menu_pointer.h"
#endif

extern "C" {
extern int g_DungeonSelectFloorParts[7];
extern int g_DungeonSelectOpenImages[7];
extern int g_DungeonSelectLockedImages[7];
extern REF(const char) g_DungeonSelectChapterParts[7];
extern REF(const char) g_DungeonSelectCursorPart;
extern REF(const char) g_DungeonSelectStartPart;
extern REF(const char) g_DungeonSelectGoalPart;
extern REF(const char) g_DungeonSelectGoalParts[3];
extern const ScreenStateFunc DungeonSelect_LoadPack_method, DungeonSelect_ReleasePack_method,
    DungeonSelect_CommitSelection_method, DungeonSelect_LoadAssets_method, DungeonSelect_UpdateIntro_method,
    DungeonSelect_UpdateSelect_method, DungeonSelect_UpdateOpen_method;
}

bool DungeonSelect_Open(void)
{
    if (!g_DungeonSelect) {
        struct DungeonSelect *dungeonSelect = 0;
        struct DungeonSelect *created = (struct DungeonSelect *)Mem_New(0x320);
        if (created) {
            DungeonSelect_Ctor(created);
            dungeonSelect = created;
        }
        g_DungeonSelect = dungeonSelect;
    }
    return g_DungeonSelect != 0;
}

void DungeonSelect_Detach(void)
{
    if (g_DungeonSelect) {
        g_DungeonSelect->done = 1;
        g_DungeonSelect = 0;
    }
}

Addr DungeonSelect_Get(void)
{
    return (Addr)g_DungeonSelect;
}

typedef struct DungeonSelectParams {
    int cursor;
    int choice;
    unsigned char finished;
} DungeonSelectParams;

void DungeonSelect_Update(DungeonSelect *dungeonSelect)
{
    DungeonSelect_CallState(dungeonSelect->state, dungeonSelect);
    FadeRect_Update((Rect *)dungeonSelect->fade);
    PopupDialog_Update((SvtSelect *)dungeonSelect->dialog);
    Layout_Update(&dungeonSelect->background);
    Layout_Update(&dungeonSelect->main);
    MenuIndicator_Update(&dungeonSelect->popup);
    DungeonSelectParams *params = (DungeonSelectParams *)&dungeonSelect->cursor;
    if (params->finished == 1)
        DungeonSelect_Detach();
}

DungeonSelect *DungeonSelect_Ctor(DungeonSelect *dungeonSelect)
{
    Task_Ctor((Task *)dungeonSelect, 0);
    dungeonSelect->vtable = DungeonSelect_vtable;
    Layout_Init(&dungeonSelect->background);
    Layout_Init(&dungeonSelect->main);
    DungeonSelectState_Ctor(dungeonSelect->state);
    Layout_Ctor(&dungeonSelect->popup);
    PopupDialog_Ctor((PopupDialog *)dungeonSelect->dialog);
    FadeRect_Ctor((FadeRect *)dungeonSelect->fade, 0xB2000000, 10, 0, 0);
    dungeonSelect->data = 0;
    dungeonSelect->scrollX = 0.0f;
    dungeonSelect->scrollY = 0.0f;
    dungeonSelect->entries = 0;
    dungeonSelect->entryCount = 0;
    dungeonSelect->requestArea = -1;
    dungeonSelect->requestEntry = 0;
    dungeonSelect->chapter = -1;
    g_GameState.flags |= GAME_SCREEN_OPEN;
    FieldUi_Disable(0);
    Field_RunScript(2);
    GameState_Set(1);
    Task_AddChild(g_RootTask, (Task *)dungeonSelect);
    Task_SetPriority((Task *)dungeonSelect, 7);
    DungeonSelect_SetState((ScreenState *)dungeonSelect->state, DungeonSelect_LoadPack_method, 0);
    return dungeonSelect;
}

void DungeonSelect_Dtor(DungeonSelect *dungeonSelect, int flag)
{
    if (dungeonSelect) {
        dungeonSelect->vtable = DungeonSelect_vtable;
        if (dungeonSelect->requestArea >= 0)
            Field_RequestArea(dungeonSelect->requestArea, dungeonSelect->requestEntry);
        else {
            FieldUi_Enable();
            Field_RunScript(1);
        }
        GameState_Set(0);
        g_GameState.flags &= ~GAME_SCREEN_OPEN;
        FadeRect_Dtor(dungeonSelect->fade, 2);
        PopupDialog_Dtor((PopupDialog *)dungeonSelect->dialog, 2);
        Layout_Dtor(&dungeonSelect->popup, 2);
        DungeonSelectState_Dtor(dungeonSelect->state, 2);
        Layout_Delete(&dungeonSelect->main, 2);
        Layout_Delete(&dungeonSelect->background, 2);
        Task_Dtor((Task *)dungeonSelect, 0);
        if (flag & 1)
            Mem_Free(dungeonSelect);
    }
}

void DungeonSelect_LoadPack(DungeonSelect *dungeonSelect)
{
    switch (dungeonSelect->step) {
    case 0:
        Pak_Request("pack/dungeon_select", 0, -1, 0, 0);
        DungeonSelect_SetPhase((DungeonSelect *)dungeonSelect->state, 1);
        break;
    case 1:
        if (!Pak_PendingCount())
            DungeonSelect_SetState((ScreenState *)dungeonSelect->state, DungeonSelect_LoadAssets_method, false);
        break;
    }
}

void DungeonSelect_LoadAssets(DungeonSelect *dungeonSelect)
{
    switch (dungeonSelect->step) {
    case 0:
        if (LayoutRes_Load("interface/dungeonselect/dun_sel_00.dat", 0x42E, (int)1) == 0 ||
            LayoutRes_Load("interface/dungeonselect/dun_sel_01.dat", 0x42F, (int)1) == 0 ||
            ResTable_Add("interface/dungeonselect/dun_sel_mot.mob", 0x42E) == 0 ||
            TexBank_Load("interface/dungeonselect/dungeon_select.txb", 0x26C, 0) == 0) {
            DungeonSelect_SetState((ScreenState *)dungeonSelect->state, DungeonSelect_Unload_method, 0);
            break;
        }
        if (LayoutRes_CenterScripts(0x42E) != 0 && LayoutRes_CenterScripts(0x42F) != 0) {
            Sound_LoadBank(g_Sound, 0xA);
            DungeonSelect_SetPhase((DungeonSelect *)dungeonSelect->state, 1);
            break;
        }
        DungeonSelect_SetState((ScreenState *)dungeonSelect->state, DungeonSelect_Unload_method, 0);
        return;
    case 1: {
        unsigned int size = 0;
        void *file;
        file = dungeonSelect->data = File_Load("interface/dungeonselect/0000.bin", 0, (int *)&size, -1, 0, 0);
        if (file != 0) {
            dungeonSelect->entries = (DungeonFloor *)file;
            dungeonSelect->entryCount = size / 0x90;
            DungeonSelect_SetState((ScreenState *)dungeonSelect->state, DungeonSelect_UpdateIntro_method, 0);
        } else {
            DungeonSelect_SetState((ScreenState *)dungeonSelect->state, DungeonSelect_Unload_method, 0);
        }
        break;
    }
    }
}

void DungeonSelect_UpdateOpen(DungeonSelect *menu)
{
    switch (menu->step) {
    case 0:
        Layout_PlayMotion(&menu->background, 2, 0, 0);
        Layout_ResetStep(&menu->background);
        if (menu->requestArea >= 0)
            Layout_PlayMotion(&menu->main, 6, 0, 0);
        else
            Layout_PlayMotion(&menu->main, 7, 0, 0);
        FadeRect_FadeOut((FadeRect *)menu->fade);
        DungeonSelect_SetPhase((DungeonSelect *)menu->state, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&menu->background) && Layout_IsMotionStop(&menu->main))
            DungeonSelect_SetState((ScreenState *)menu->state, DungeonSelect_Unload_method, 0);
        break;
    }
}

void DungeonSelect_Unload(DungeonSelect *dungeonSelect)
{
    Layout_Release(&dungeonSelect->main);
    Layout_Release(&dungeonSelect->background);
    File_Free(dungeonSelect->data);
    Sound_FreeBank(g_Sound, 0xA);
    TexBank_Free(0x26C);
    ResTable_Remove(0x42E);
    LayoutRes_Unload(0x42F);
    LayoutRes_Unload(0x42E);
    DungeonSelect_SetState((ScreenState *)dungeonSelect->state, DungeonSelect_ReleasePack_method, 0);
}

void DungeonSelect_ReleasePack(int screen)
{
    Pak_Release((Addr)("pack/dungeon_select.pak"));
    DungeonSelect_SetState((ScreenState *)AS_POINTER(screen + 272), DungeonSelect_CommitSelection_method, 0);
}

struct V {
    int a;
    int b;
    bool f;
};

void DungeonSelect_CommitSelection(DungeonSelect *dungeonSelect)
{
    struct V params;
    params.a = dungeonSelect->cursor;
    params.b = dungeonSelect->choice;
    params.f = true;
    DungeonSelect_SetParam(dungeonSelect->state, &params);
}

typedef struct Ent {
    int a;
    int b;
} Ent;

extern "C" {
extern Ent g_DungeonSelectFloorImages[UNSIZED];
}

void DungeonSelect_RefreshFloors(char *screen, int selected)
{
    int start, empty;
    unsigned int i;
    if (selected < 0)
        return;
    start = 0;
    empty = 3 - selected;
    if (empty < 0) {
        start = -empty;
        empty = 0;
    }
    Layout_SetPartNamed((Layout *)(screen + 0xB0), "floor_name", g_DungeonSelectFloorImages[selected].b);
    for (i = 0; i < 7; i++) {
        Addr part = g_DungeonSelectFloorParts[i];
        if (!DungeonSelect_GetFloor((DungeonSelect *)screen, start))
            Layout_ClearPartImageNamed((Layout *)(screen + 0xB0), (const char *)part);
        else if ((int)i < empty)
            Layout_ClearPartImageNamed((Layout *)(screen + 0xB0), (const char *)part);
        else if ((unsigned int)start < 20) {
            Layout_SetPartNamed((Layout *)(screen + 0xB0), (const char *)part, g_DungeonSelectFloorImages[start].a);
            start++;
        } else
            Layout_ClearPartImageNamed((Layout *)(screen + 0xB0), (const char *)part);
    }
}

void DungeonSelect_ShowChapterParts(DungeonSelect *dungeonSelect, int chapter)
{
    if (chapter >= 0 && (unsigned int)chapter < 7) {
        int maxChapter = DungeonSelect_GetMaxChapter(dungeonSelect);
        for (int i = 0; (unsigned int)i < 7; i++) {
            Layout_ClearPartImageNamed(&dungeonSelect->background, g_DungeonSelectChapterParts[i]);
            int image = g_DungeonSelectLockedImages[i];
            if (i <= maxChapter)
                image = g_DungeonSelectOpenImages[i];
            Layout_SetPartNamed(&dungeonSelect->background, g_DungeonSelectChapterParts[i], image);
        }
    }
}

int DungeonSelect_CountOpenFloors(DungeonSelect *dungeonSelect)
{
    int count = 0;
    for (int i = 0; i < dungeonSelect->entryCount; i++) {
        if (DungeonSelect_GetFloor(dungeonSelect, i))
            count++;
    }
    return count;
}

Addr DungeonSelect_GetFloorName(DungeonSelect *dungeonSelect, int index)
{
    DungeonFloor *floor = DungeonSelect_GetFloor(dungeonSelect, index);
    if (floor == 0)
        return 0;
    if ((int)strlen(floor->name) <= 0)
        return 0;
    return (Addr)floor;
}

int DungeonSelect_GetMaxChapter(DungeonSelect *dungeonSelect)
{
    int maxChapter = -1;
    int count = DungeonSelect_CountOpenFloors(dungeonSelect);
    for (int i = 0; i < count; i++) {
        DungeonFloor *floor = DungeonSelect_GetFloor(dungeonSelect, i);
        if (floor)
            maxChapter = maxChapter < floor->chapter ? floor->chapter : maxChapter;
    }
    return maxChapter;
}

typedef struct E {
    char p[0x7C];
    int openFlag;
    int clearFlag;
    int seenFlag;
    char p2[0x90 - 0x88];
} E;

void *DungeonSelect_FindNewFloor(DungeonSelect *dungeonSelect)
{
    int i;
    for (i = 0; i < dungeonSelect->entryCount; i++) {
        E *e = &((E *)dungeonSelect->entries)[i];
        if (Flag_Get(e->openFlag) && !Flag_Get(e->seenFlag))
            return &(dungeonSelect->entries)[i];
    }
    return 0;
}

struct S {
    char pad[0x30];
    char v[4];
};

void *DungeonSelect_GetNewFloorChapter(Addr screen)
{
    S *newFloor = (S *)DungeonSelect_FindNewFloor((DungeonSelect *)screen);
    if (!newFloor)
        return 0;
    return newFloor->v;
}

struct Msg {
    int a;
    int b;
    unsigned char c;

    Msg(const Msg &o) : a(o.a), b(o.b), c(o.c) {}
};

struct SM {
    char p[16];
    int v;
    Msg m;
};

struct UpdateIntroEnt {
    char p[132];
    int seenFlag;
};

inline void SetC(Layout *self, LayoutColor color)
{
    for (int i = 0; i < self->partCount; i++)
        Layout_OverridePartColor(self, i, color);
}

struct C {
    char p[80];
    Layout a, b;
    SM sm;
    Layout ind;
    char d190[256];
    int dialogState;
    char q[0x2C];
    char fade[0x30];
    float scrollX, scrollY;
    char r[20];
    int requestArea, requestEntry, chapter;
};

inline void RaisePart(Layout *layout, const char *part, int amount)
{
    Layout_SetPartPriorityNamed(layout, part, Layout_GetPartPriorityNamed(layout, part) + amount);
}

extern "C" {
void DungeonSelect_UpdateIntro(C *screen)
{
    switch (screen->sm.v) {
    case 0: {
        Vec2A noOffset;
        Layout_Setup(&screen->a, 0x42E, 0x42E, 0x26C, 0, true);
        Layout_SetFlags(&screen->a, g_LayoutUseKeyOffsets);
        Layout_PlayMotion(&screen->a, 0, 0, 0);
        Layout_Setup(&screen->b, 0x42F, 0x42E, 0x26C, 0, true);
        Layout_PlayMotion(&screen->b, 3, 0, 0);
        NamedId marks[2] = {{"point_start02", 0x1340058}, {"point_goal_02", 0x1340058}};
        for (int i = 0; i < sizeof(marks) / sizeof(marks[0]); i++)
            Layout_SetPartNamed(&screen->b, marks[i].name, marks[i].id);
        RaisePart(&screen->b, "point_start01", 2);
        RaisePart(&screen->b, "point_goal_01", 2);
        RaisePart(&screen->b, "point_start02", 1);
        RaisePart(&screen->b, "point_goal_02", 1);
        DungeonSelect_RefreshFloors((char *)screen, 0);
        int firstChapter = 0;
        DungeonSelect_ShowChapterParts((DungeonSelect *)screen, firstChapter);
        screen->chapter = firstChapter;
        FadeRect_FadeIn((FadeRect *)screen->fade);
        LayoutColor color;
        int lastFloor = DungeonSelect_CountOpenFloors((DungeonSelect *)screen) - 1;
        if (lastFloor >= 0) {
            Msg params = screen->sm.m;
            params.a = lastFloor;
            DungeonSelect_SetParam(&screen->sm, &params);
            if (DungeonSelect_GetFloor((DungeonSelect *)screen, params.a)) {
                DungeonSelect_RefreshFloors((char *)screen, params.a);
                int chapter = DungeonSelect_GetMaxChapter((DungeonSelect *)screen);
                DungeonSelect_ShowChapterParts((DungeonSelect *)screen, chapter);
                screen->chapter = chapter;
                screen->scrollY = chapter * -40.0f;
                Layout_SetPartOffsetNamed(&screen->a, "img_00", (const Vec2 *)&screen->scrollX);
            }
        }
        MenuIndicator_Init(&screen->ind);
        color.word = 0;
        SetC(&screen->ind, color);
        noOffset.x = 0.0f;
        noOffset.y = 0.0f;
        Layout_SetAllPartOffsets(&screen->ind, (const Vec2 *)&noOffset);
        Layout_SetLayer(&screen->ind, 1);
        Layout_SetPriority(&screen->ind, 0xE);
        DungeonSelect_SetPhase((DungeonSelect *)&screen->sm, 1);
        break;
    }
    case 1:
        if (Layout_IsMotionStop(&screen->a) && Layout_IsMotionStop(&screen->b)) {
            void *newFloorChapter = DungeonSelect_GetNewFloorChapter((Addr)screen);
            if (newFloorChapter) {
                PopupDialog_SetNoPause((PopupDialog *)screen->d190, 1);
                PopupDialog_SetMode((PopupDialog *)screen->d190, 1);
                PopupDialog_SetLayer((PopupDialog *)screen->d190, 1);
                PopupDialog_SetText((PopupDialog *)screen->d190, (const char *)newFloorChapter, 0);
                Se_Play(6);
                DungeonSelect_SetPhase((DungeonSelect *)&screen->sm, 2);
            } else {
                Layout_TryPlayMotion(&screen->b, 5, 0, 0);
                DungeonSelect_SetState((ScreenState *)&screen->sm, DungeonSelect_UpdateSelect_method, 0);
            }
        }
        break;
    case 2:
        if (screen->dialogState == 3) {
            UpdateIntroEnt *entry = (UpdateIntroEnt *)DungeonSelect_FindNewFloor((DungeonSelect *)screen);
            if (entry)
                Flag_Set(entry->seenFlag, 1);
            Layout_TryPlayMotion(&screen->b, 5, 0, 0);
            DungeonSelect_SetState((ScreenState *)&screen->sm, DungeonSelect_UpdateSelect_method, 0);
        }
        break;
    }
}
}

struct PMF {
    int a;
    int b;
};

struct O {
    struct PMF current;
    struct PMF previous;
    int phase;
    int cursor;
    int choice;
    unsigned char finished;
};

extern "C" {
extern struct PMF DungeonSelect_NoState_method;
}

void *DungeonSelectState_Ctor(void *stateArg)
{
    O *state = (O *)stateArg;
    state->current = DungeonSelect_NoState_method;
    state->previous = DungeonSelect_NoState_method;
    state->phase = 0;
    state->cursor = 0;
    state->choice = 0;
    state->finished = 0;
    return state;
}

void DungeonSelectState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

struct O;
typedef void (O::*Fn)();

void DungeonSelect_CallState(const void *state, DungeonSelect *dungeonSelect)
{
    if (HAS_METHOD(state))
        CALL_METHOD(((O *)dungeonSelect), state);
}

void DungeonSelect_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force)
{
    bool same = state->current == *method;
    bool changed = !same;
    if (force)
        changed = true;
    if (changed) {
        state->previous = state->current;
        state->current = *method;
        state->phase = 0;
    }
}

void DungeonSelect_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    DungeonSelect_SetStateRef(state, &copy, force);
}

void DungeonSelect_SetPhase(DungeonSelect *dungeonSelect, int phase)
{
    dungeonSelect->phase = phase;
}

struct SetParamMsg {
    int a;
    int b;
    unsigned char c;
};

inline bool operator==(const SetParamMsg &x, const SetParamMsg &y)
{
    return x.a == y.a && x.b == y.b && x.c == y.c;
}

struct SetParamView {
    char pad[0x14];
    SetParamMsg m;
};

inline bool operator!=(const SetParamMsg &x, const SetParamMsg &y)
{
    return !(x == y);
}

void DungeonSelect_SetParam(void *state, const void *params)
{
    if (*((const SetParamMsg *)params) != ((SetParamView *)state)->m)
        ((SetParamView *)state)->m = *((const SetParamMsg *)params);
}

bool DungeonSelect_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}

bool DungeonSelect_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return DungeonSelect_StateRefEquals(state, &copy);
}

DungeonFloor *DungeonSelect_GetFloor(DungeonSelect *dungeonSelect, int index)
{
    int openFlag;
    DungeonFloor *floor;
    if (index < 0 || index >= dungeonSelect->entryCount ||
        (floor = &dungeonSelect->entries[index], openFlag = floor->openFlag,
            openFlag >= 0 && Flag_Get(openFlag) == 0)) {
        return 0;
    }
    return floor;
}

bool DungeonSelect_IsFloorCleared(DungeonSelect *dungeonSelect, int index)
{
    DungeonFloor *floor = DungeonSelect_GetFloor(dungeonSelect, index);
    if (floor) {
        if (floor->clearFlag < 0)
            return 1;
        if (Flag_Get(floor->clearFlag))
            return 1;
    }
    return 0;
}

typedef Vec2WA V2;

typedef Vec2WA Pt;

struct Sel {
    int a, b;
    unsigned char c;
};

static inline void SetDigit(Layout *layout, const char *part, int digit)
{
    Layout_SetPartNamed(layout, part, 0x1340016 + digit);
}

void DungeonSelect_Draw(DungeonSelect *dungeonSelect)
{
    if (DungeonSelect_IsState((ScreenState *)dungeonSelect->state, DungeonSelect_UpdateIntro_method) ||
        DungeonSelect_IsState((ScreenState *)dungeonSelect->state, DungeonSelect_UpdateSelect_method) ||
        DungeonSelect_IsState((ScreenState *)dungeonSelect->state, DungeonSelect_UpdateOpen_method)) {
        Sel sel;
        Sel *selPtr = &sel;
        sel.a = dungeonSelect->cursor;
        sel.b = dungeonSelect->choice;
        sel.c = dungeonSelect->finished;
        FadeRect_Draw((FadeRect *)dungeonSelect->fade);
        PopupDialog_Draw((PopupDialog *)dungeonSelect->dialog);
        V2 pos;
        V2 *posPtr = &pos;
        pos.x = pos.y = 0.0f;
        pos.y += sel.b * 19.0f;
        Layout_SetPartOffsetNamed(&dungeonSelect->main, g_DungeonSelectCursorPart, (const Vec2 *)&pos);
        unsigned int litColor = 0xFFD1DB29, dimColor = 0xFF4C4C06;
        Layout_SetPartRgbNamed(
            &dungeonSelect->main, g_DungeonSelectStartPart, *(LayoutColor *)(sel.b ? &litColor : &dimColor));
        Layout_SetPartRgbNamed(
            &dungeonSelect->main, g_DungeonSelectGoalPart, *(LayoutColor *)(sel.b == 0 ? &litColor : &dimColor));
        bool isFloorCleared = DungeonSelect_IsFloorCleared(dungeonSelect, sel.a);
        for (unsigned int i = 0; i < 3; i++)
            Layout_ShowPartNamed(&dungeonSelect->main, g_DungeonSelectGoalParts[i], isFloorCleared);
        DungeonFloor *floor = DungeonSelect_GetFloor(dungeonSelect, sel.a);
        if (floor) {
            int fanCount = floor->fanCount;
            if (fanCount >= 100)
                fanCount = 99;
            SetDigit(&dungeonSelect->main, "dun_lv01", fanCount / 10);
            SetDigit(&dungeonSelect->main, "dun_lv00", fanCount % 10);
        }
        V2 size;
        V2 *sizePtr = &size;
        size.x = 15.0f;
        size.y = 15.0f;
        bool hasName = 0;
        const char *name = (const char *)DungeonSelect_GetFloorName(dungeonSelect, sel.a);
        if (Var_Get(VAR_STORY_PROGRESS) < 0x46A)
            name = 0;
        if (name) {
            Pt partPos;
            partPos.x = 0.0f;
            partPos.y = 0.0f;
            Vec2WA *posPtr = &partPos;
            Addr id = Layout_FindPart(&dungeonSelect->main, "sent_font");
            Layout_GetPartPos(&dungeonSelect->main, id, (Vec2 *)posPtr);
            V2 textPos;
            V2 *textPosPtr = &textPos;
            textPos.x = partPos.x;
            textPos.y = partPos.y;
            int width = Text_Measure(name, (int)size.x, -1);
            textPos.x -= width;
            textPos.x += size.x;
            textPos.y += size.y * 0.5f;
            LayoutColor textColor = Layout_GetPartColorNamed(&dungeonSelect->main, "sent_font");
            Layout_DrawText(
                &dungeonSelect->main, (const Vec2 *)&textPos, (const Vec2 *)&size, name, textColor.word, 0, 3);
            hasName = 1;
        }
        Layout_ShowPartNamed(&dungeonSelect->main, "sentinel", hasName);
        Layout_ShowPartNamed(&dungeonSelect->main, "sent_font", hasName);
        Layout_Draw(&dungeonSelect->background);
        Layout_Draw(&dungeonSelect->main);
        {
            Addr id = Layout_FindPart(&dungeonSelect->main, "point_select01");
            Vec2WA cursorPos;
            cursorPos.x = 0.0f;
            cursorPos.y = 0.0f;
            Layout_GetPartPos(&dungeonSelect->main, id, (Vec2 *)&cursorPos);
            cursorPos.y += sel.b * 19.0f;
            LayoutColor cursorColor = Layout_GetPartColorNamed(&dungeonSelect->main, g_DungeonSelectCursorPart);
            cursorColor.b = 0xFF;
            cursorColor.g = 0xFF;
            cursorColor.r = 0xFF;
            (*(Vec2WA *)&dungeonSelect->popup.pos) = cursorPos;
            LayoutColor copied = cursorColor;
            LayoutColor partColor;
            partColor.word = copied.word;
            for (int i = 0; i < dungeonSelect->popup.partCount; i++)
                Layout_SetPartColor(&dungeonSelect->popup, i, partColor);
        }
        MenuIndicator_Draw(&dungeonSelect->popup);
    }
}

struct UpdateSelectC {
    char p[80];
    Layout a, b;
    SM sm;
    char q[0x2F0 - 0x130];
    float scrollX, scrollY;
    char r[20];
    int requestArea, requestEntry, chapter;
};

extern "C" {
extern void DungeonSelect_UpdateSelect(UpdateSelectC *c)
{
    Msg g = c->sm.m;
    switch (c->sm.v) {
    case 0:
#ifdef CCC_PORT
    {
        const MenuGrid grid = {0.0f, 134.0f - 28.0f * (float)g.a, 480.0f, 28.0f, 1,
            DungeonSelect_CountOpenFloors((DungeonSelect *)c), 0, 1};
        MenuPointer_ReportGrid(&grid, 0, g.a);
    }
#endif
        if (MenuInput_IsCrossPressed(1)) {
            DungeonSelect_SetState((ScreenState *)&c->sm, DungeonSelect_UpdateOpen_method, 0);
        } else if (MenuInput_IsCirclePressed(3)) {
            g.b = 0;
            Layout_PlayMotion(&c->b, 4, 1, 0);
            DungeonSelect_SetPhase((DungeonSelect *)&c->sm, 1);
        } else {
            int m = DungeonSelect_CountOpenFloors((DungeonSelect *)c) - 1;
            if (m < 0)
                m = 0;
            if (MenuInput_SelectUpDown(&g.a, m, 0, 1)) {
                DungeonFloor *e = DungeonSelect_GetFloor((DungeonSelect *)c, g.a);
                if (e) {
                    DungeonSelect_RefreshFloors((char *)c, g.a);
                    if (c->chapter != e->chapter) {
                        bool back = 0;
                        if (e->chapter < c->chapter)
                            back = 1;
                        c->chapter = e->chapter;
                        if (back == 1)
                            c->scrollY = c->chapter * -40.0f;
                        Layout_PlayMotion(&c->a, 1, 1, back);
                        Layout_ResetStep(&c->a);
                        DungeonSelect_SetPhase((DungeonSelect *)&c->sm, 4);
                    }
                }
            }
        }
        break;
    case 4:
        if (Layout_IsMotionStopAt(&c->a, 1)) {
            Layout_PlayMotion(&c->a, 1, 1, 0);
            Layout_SetStep(&c->a, 0);
            if (c->chapter > 0)
                c->scrollY = c->chapter * -40.0f;
            else if (c->chapter == 0)
                c->scrollY = 0.0f;
            DungeonSelect_SetPhase((DungeonSelect *)&c->sm, 0);
        }
        break;
    case 1:
        if (Layout_IsMotionStop(&c->b))
            DungeonSelect_SetPhase((DungeonSelect *)&c->sm, 2);
        break;
    case 2:
        if (MenuInput_IsCrossPressed(1)) {
            Layout_PlayMotion(&c->b, 4, 1, 1);
            DungeonSelect_SetPhase((DungeonSelect *)&c->sm, 3);
        } else if (MenuInput_IsCirclePressed(3)) {
            DungeonFloor *e = DungeonSelect_GetFloor((DungeonSelect *)c, g.a);
            if (e) {
                int v = g.b == 0 ? e->area : e->clearedArea;
                if (Flag_Get(e->altFlag))
                    v = g.b == 0 ? e->altArea : e->altClearedArea;
                c->requestArea = v;
                c->requestEntry = g.b == 0 ? e->entry : e->clearedEntry;
                DungeonSelect_SetState((ScreenState *)&c->sm, DungeonSelect_UpdateOpen_method, 0);
            }
            DungeonSelect_SetState((ScreenState *)&c->sm, DungeonSelect_UpdateOpen_method, 0);
        } else if (DungeonSelect_IsFloorCleared((DungeonSelect *)c, g.a)) {
            MenuInput_SelectUpDown(&g.b, 1, 0, 1);
        }
        break;
    case 3:
        if (Layout_IsMotionStop(&c->b)) {
            Layout_TryPlayMotion(&c->b, 5, 0, 0);
            DungeonSelect_SetPhase((DungeonSelect *)&c->sm, 0);
        }
        break;
    }
    Layout_SetPartOffsetNamed(&c->a, "img_00", (const Vec2 *)&c->scrollX);
    DungeonSelect_SetParam(&c->sm, &g);
}

extern "C" {
typedef struct Rect {
    float x, y;
    int w, h;
} Rect;

typedef struct Select {
    char pad00[0x4C];
    REF(Mob) mob;
    char indicator[0x24];
    int partCount;
    char pad78[0x18];
    Rect indicatorPos;
    char padA0[0x14];
    int row;
    int previousRow;
} Select;

void Select_UpdateLayout(Select *select)
{
    int basePart = Mob_FindPart(select->mob->layout, "list_base00");
    int namePart = Mob_FindPart(select->mob->layout, "list_nm00");
    int fontPart = Mob_FindPart(select->mob->layout, "list_font00");
    Rect cursorPos;
    Rect r10, r20, r30;
    Rect r40, r50, r60;
    Rect r70, r80, r90;
    Rect indicatorPos;
    if (select->mob->animIndex == 2) {
        Mob_GetPartPos(select->mob->layout, basePart, &r40);
        Mob_GetPartPos(select->mob->layout, namePart, &r50);
        Mob_GetPartPos(select->mob->layout, fontPart, &r60);
        Mob_GetPartPos(select->mob->layout, basePart + 4, &r10);
        Mob_GetPartPos(select->mob->layout, namePart + 4, &r20);
        Mob_GetPartPos(select->mob->layout, fontPart + 4, &r30);
    } else if (select->row != select->previousRow) {
        Mob_GetPartPos(select->mob->layout, basePart, &r40);
        Mob_GetPartPos(select->mob->layout, namePart, &r50);
        Mob_GetPartPos(select->mob->layout, fontPart, &r60);
        Mob_GetPartPos(select->mob->layout, basePart + 1, &r70);
        Mob_GetPartPos(select->mob->layout, namePart + 1, &r80);
        Mob_GetPartPos(select->mob->layout, fontPart + 1, &r90);
        Mob_GetPartPos(select->mob->layout, basePart + 4, &r10);
        Mob_GetPartPos(select->mob->layout, namePart + 4, &r20);
        Mob_GetPartPos(select->mob->layout, fontPart + 4, &r30);
    }
    int cursorPart = Mob_FindPart(select->mob->layout, "cursor");
    if (cursorPart != -1) {
        LayoutColor partColor = Mob_GetPartColor(select->mob->layout, cursorPart);
        LayoutColor color1 = partColor;
        LayoutColor color2 = partColor;
        LayoutColor *colorPtr = &partColor;
        LayoutColor *color1Ptr = &color1;
        for (int i = 0; i < select->partCount; i++) {
            Layout_SetPartAlpha((Layout *)select->indicator, i, color2);
        }
        Mob_GetPartPos(select->mob->layout, cursorPart, &cursorPos);
        indicatorPos.x = cursorPos.x;
        indicatorPos.y = cursorPos.y;
        select->indicatorPos = indicatorPos;
    }
}
}
}
