#include "game/name_entry.h"
#include "game/char_table_funcs.h"
#include "game/chara_param_funcs.h"
#include "game/chunk_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/file_ref_funcs.h"
#include "game/game_flags.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/master_param_funcs.h"
#include "game/mem_funcs.h"
#include "game/menu_input_funcs.h"
#include "game/name_entry_funcs.h"
#include "game/name_entry_globals.h"
#include "game/name_entry_res_funcs.h"
#include "game/name_entry_state_funcs.h"
#include "game/name_request.h"
#include "game/pad.h"
#include "game/popup_dialog_funcs.h"
#include "game/res_table_funcs.h"
#include "game/save.h"
#include "game/save_funcs.h"
#include "game/screen_state.h"
#include "game/scroll_bar_funcs.h"
#include "game/se_funcs.h"
#include "game/se_ids.h"
#include "game/selection_parts.h"
#include "game/state_of.h"
#include "game/string_list_funcs.h"
#include "game/table_funcs.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/vec.h"
#include "game/vec_copy.h"

extern "C" {
extern char *g_NameEntryBlankNick;
extern const char *g_NameEntryFont02Part;
extern const char *g_NameEntryFont03Part;
extern const char *g_NameEntryFont01Part;
extern char g_NameEntryTableChar[3];
extern const char D_089B847C[1];
extern const char D_089B8488[1];
extern const char D_089B8494[1];
extern const char D_089B84A0[1];
extern StateOf<NameEntryParams> *NameEntryState_Ctor(StateOf<NameEntryParams> *s);
extern int g_NameEntryTableReady0;
extern int g_NameEntryTableReady1;
extern int g_NameEntryTableReady2;
extern Pos2W g_NameEntryTablePos0;
extern Pos2W g_NameEntryTablePos1;
extern Pos2W g_NameEntryTablePos2;
void Vfpu_Vec2Add(Pos2W *, const Pos2W *, const Pos2W *);
extern ScreenStateFunc D_089B84C0;
extern const char s_select_base_add[1], s_enter_chara[1], s_font_00_4[1];
extern const ScreenStateFunc NameEntry_UpdateGender_method, NameEntry_UpdateName_method, NameEntry_UpdateNick_method,
    NameEntry_UpdateConfirm_method, NameEntry_UpdateOpen_method, NameEntry_UpdateMessage_method,
    NameEntry_UpdateFinish_method;
extern char s_tab_font00[1], s_tab_font01[1], s_tab_font02[1], s_tab_font03[1], s_tab_font04[1];
}

int NameEntry_Open(void)
{
    int temp_a1;
    int temp_v0;
    int var_s1;

    if (g_NameEntry == 0) {
        temp_a1 = g_GameState.flags | 0x100000;
        g_GameState.flags = temp_a1;
        var_s1 = 0;
        temp_v0 = (int)Mem_New(0x350);
        if (temp_v0 != 0) {
            NameEntry_Init((NameEntryView *)temp_v0);
            var_s1 = temp_v0;
        }
        g_NameEntry = (NameEntry *)var_s1;
    }
    return g_NameEntry != 0;
}

void NameEntry_Close(void)
{
    if (g_NameEntry) {
        g_NameEntry->done = 1;
        g_NameEntry = 0;
    }
    g_GameState.flags &= ~GAME_SCREEN_OPEN;
}

int NameEntry_IsDone(void)
{
    return (int)g_NameEntry;
}

void NameEntry_Unload(NameEntry *entry)
{
    TexBank_Free(0x12D);
    ResTable_Remove(0x401);
    LayoutRes_Unload(0x401);
    FileRef_Free((FileRef *)((char *)entry + 76));
    StringList_Free(entry->files);
    NameEntryRes_Release(((char *)&entry->files));
}

struct Scr {
    char p[0x44];
    void *vtable;
};

struct H {
    int flags;
    char *self;

    H(char *s, int f)
    {
        self = s;
        flags = f;
    }
};

void NameEntry_Dtor(char *self, int flags)
{
    int g = flags;
    char *q = self;
    if (q) {
        char *v = q;
        H h(q, g);
        q = NameEntry_vtable;
        ((Scr *)v)->vtable = q;
        char *a = (char *)v + 0x1F0;
        ScrollBar_Release(a);
        q = h.self;
        char *c = q + 0x28C;
        CharTable_Clear((CharTable *)c);
        q = h.self;
        Layout *layout = (Layout *)(q + 0x60);
        Layout_Release(layout);
        q = h.self;
        NameEntry_Unload((NameEntry *)q);
        q = h.self;
        NameEntryState_Dtor(q + 0x2A8, 2);
        CharTable_Dtor((CharTable *)c, 2);
        q = h.self;
        FileBuf_Dtor((int)(q + 0x280), 2);
        ScrollBar_Dtor(a, 2);
        q = h.self;
        PopupDialog_Dtor((PopupDialog *)(q + 0xC0), 2);
        Layout_Delete(layout, 2);
        q = h.self;
        NameEntryRes_Dtor(q + 0x48, 2);
        q = h.self;
        Task_Dtor((Task *)q, 0);
        q = h.self;
        g = h.flags;
        if (g & 1)
            Mem_Free(q);
    }
}

void NameEntry_UpdateOpen(NameEntry *nameEntry)
{
    switch (nameEntry->state.phase) {
    case 0:
        Layout_ShowPartNamed(&nameEntry->layout, s_select_base_add, 0);
        Layout_PlayMotion(&nameEntry->layout, 0, 0, 0);
        NameEntry_SetPhase(&nameEntry->state, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&nameEntry->layout) == 1)
            NameEntry_SetState(&nameEntry->state, NameEntry_UpdateGender_method, 0);
        break;
    }
}

typedef struct CursorScreen {
    char pad00[0xC0];
    char panel[0xD0];
    Vec2A origin;
    char pad1A0[0x104];
    void *table;
    char state[16];
    int step;
    char pad2BC[0x34];
    float x, y;
    char pad2F8[0x30];
    int first, last, nick, index;
    char pad338[8];
    unsigned char nextField, active;
} CursorScreen;

void NameEntry_UpdateMessage(void *screen)
{
    int step = ((CursorScreen *)screen)->step;
    ((CursorScreen *)screen)->y = 0.0f;
    if (NameEntry_IsPrevState((ScreenState *)(((CursorScreen *)screen)->state), NameEntry_UpdateName_method)) {
        if (!((CursorScreen *)screen)->nextField) {
            ((CursorScreen *)screen)->x = (float)(((CursorScreen *)screen)->first * 18);
        } else {
            int last = ((CursorScreen *)screen)->last;
            if (last >= 4)
                last = 3;
            ((CursorScreen *)screen)->x = (float)(last * 18 + 80);
        }
    } else if (NameEntry_IsPrevState((ScreenState *)(((CursorScreen *)screen)->state), NameEntry_UpdateNick_method) ==
               1) {
        ((CursorScreen *)screen)->x = (float)(((CursorScreen *)screen)->nick * 18);
    }
    ((CursorScreen *)screen)->active = 1;
    switch (step) {
    case 0: {
        void *entry = (void *)StringList_Find(((CursorScreen *)screen)->table, ((CursorScreen *)screen)->index);
        PopupDialog_SetMode((PopupDialog *)(((CursorScreen *)screen)->panel), 1);
        PopupDialog_SetText((PopupDialog *)(((CursorScreen *)screen)->panel), (const char *)entry, 0);
        Vec2A origin;
        origin.x = 0.0f;
        origin.y = 0.0f;
        ((CursorScreen *)screen)->origin = origin;
        NameEntry_SetPhase((ScreenState *)(((CursorScreen *)screen)->state), 1);
        break;
    }
    case 1:
        if (!PopupDialog_IsOpen((PopupDialog *)(((CursorScreen *)screen)->panel)))
            NameEntry_SetPhase((ScreenState *)(((CursorScreen *)screen)->state), 2);
        break;
    case 2:
        NameEntry_RestoreState(((CursorScreen *)screen)->state);
        break;
    }
}

bool NameEntry_HasFamilyName(NameEntry *entry)
{
    char *p = ((char *)&entry->params);
    return memcmp(p + 16, g_NameEntryBlankName, 8) != 0;
}

bool NameEntry_HasGivenName(NameEntry *entry)
{
    char *p = ((char *)&entry->params);
    return memcmp(p + 4, g_NameEntryBlankName, 8) != 0;
}

bool NameEntry_HasNick(NameEntry *entry)
{
    char *p = ((char *)&entry->params);
    return memcmp(p + 28, g_NameEntryBlankNick, 8) != 0;
}

struct Label {
    int count;
    char value[12];
    char name[12];
    char text[12];
};

void NameEntry_DrawName(NameEntry *menu)
{
    Label *label = ((Label *)&menu->params);
    LayoutColor color = Layout_GetPartColorNamed(&menu->layout, g_NameEntryFont02Part);
    const char *name = label->name;
    if (name) {
        Pos2 pos(0.0f, 0.0f);
        Layout_GetPartPos(&menu->layout, Layout_FindPart(&menu->layout, g_NameEntryFont02Part), (Vec2 *)&pos);
        pos.y += g_LayoutTextOffsetY;
        Pos2 size(18.0f, 18.0f);
        Layout_DrawText(&menu->layout, (const Vec2 *)&pos, (const Vec2 *)&size, name, color.word, 0, 3);
    }
    const char *value = label->value;
    if (value) {
        Pos2 pos(0.0f, 0.0f);
        Layout_GetPartPos(&menu->layout, Layout_FindPart(&menu->layout, g_NameEntryFont02Part), (Vec2 *)&pos);
        pos.x += 80.0f;
        pos.y += g_LayoutTextOffsetY;
        Pos2 size(18.0f, 18.0f);
        Layout_DrawText(&menu->layout, (const Vec2 *)&pos, (const Vec2 *)&size, value, color.word, 0, 3);
    }
}

struct DrawNickLabel {
    char pad[0x1C];
    char text[1];
};

void NameEntry_DrawNick(NameEntry *menu)
{
    LayoutColor color = Layout_GetPartColorNamed(&menu->layout, g_NameEntryFont03Part);
    DrawNickLabel *label = ((DrawNickLabel *)&menu->params);
    const char *text = label->text;
    if (text) {
        Pos2 pos(0.0f, 0.0f);
        Layout_GetPartPos(&menu->layout, Layout_FindPart(&menu->layout, g_NameEntryFont03Part), (Vec2 *)&pos);
        pos.y += g_LayoutTextOffsetY;
        Pos2 size(18.0f, 18.0f);
        Layout_DrawText(&menu->layout, (const Vec2 *)&pos, (const Vec2 *)&size, text, color.word, 0, 3);
    }
}

struct DrawGenderLabel {
    int count;
    char pad[0x18];
    char text[1];
};

struct Menu {
    char pad[0x60];
    Layout layout;
    char pad2[0x1E4];
    void *strings;
    char pad3[0x2BC - 0x2A8];
    DrawGenderLabel label;

    const char *text(int id) { return StringList_Find(strings, id); }
};

void NameEntry_DrawGender(NameEntry *menu)
{
    LayoutColor color = Layout_GetPartColorNamed(&((Menu *)menu)->layout, g_NameEntryFont01Part);
    Pos2 pos(0.0f, 0.0f);
    Layout_GetPartPos(
        &((Menu *)menu)->layout, Layout_FindPart(&((Menu *)menu)->layout, g_NameEntryFont01Part), (Vec2 *)&pos);
    pos.y += g_LayoutTextOffsetY;
    Pos2 size(19.0f, 19.0f);
    DrawGenderLabel *label = &((Menu *)menu)->label;
    const char *text = ((Menu *)menu)->text(label->count == 0 ? -10 : -11);
    if (text) {
        Layout_DrawText(&((Menu *)menu)->layout, (const Vec2 *)&pos, (const Vec2 *)&size, text, color.word, 0, 3);
    }
}

inline bool Lt(int r)
{
    return r < 19;
}

char *NameEntry_GetTableChar(NameEntry *entry, int mode)
{
    int id = (*(int *)&entry->strings);
    if (!id)
        return 0;
    int n = entry->column;
    int page9 = entry->tab;
    n -= 1;
    if (n < 0)
        return 0;
    int W = 5;
    int base = 0;
    int row = n / W * W + page9;
    bool ok;
    switch (mode) {
    case 0:
        base = 0;
        ok = Lt(row);
        if (!ok)
            return 0;
        break;
    case 1:
        base = 19;
        ok = Lt(row);
        if (!ok)
            return 0;
        break;
    case 2:
        base = 38;
        break;
    case 3:
        return 0;
    }
    char *t = (char *)StringList_Find((void *)id, base + row);
    if (!t)
        return 0;
    memset(g_NameEntryTableChar, 0, 3);
    int k = n % W * 2;
    if (!(k < (int)strlen(t)))
        return 0;
    char *c = t;
    c += k;
    g_NameEntryTableChar[0] = c[0];
    g_NameEntryTableChar[1] = c[1];
    if (!memcmp(g_NameEntryTableChar, g_NameEntryBlankChar, 2))
        return 0;
    return g_NameEntryTableChar;
    return 0;
}

unsigned int NameEntry_FindKanjiRow(NameEntry *entry, const char *key, unsigned int *out)
{
    unsigned int n;
    char want[2], got[2];
    char *s;
    unsigned int i, j;
    void *t;
    entry->kanjiRow = -1;
    if (key) {
        memset(want, 0, 4);
        want[0] = key[0];
        want[1] = key[1];
        i = 0;
        t = entry->kanjiTable;
        while (1) {
            n = CharTable_GetRowCount((CharTable *)t);
            j = 0;
            if (n <= i)
                break;
            for (; n = CharTable_GetRowLength(t, i), j < n; j++) {
                memset(got, 0, 4);
                s = 0;
                if (CharTable_Get((int)t, &s, i, j) == 1) {
                    got[0] = s[0];
                    got[1] = s[1];
                    if (got[0] == want[0] && got[1] == want[1]) {
                        out[0] = i;
                        out[1] = j;
                        entry->kanjiRow = i;
                        return 1;
                    }
                }
            }
            i++;
        }
    }
    return 0;
}

char *NameEntry_GetPressedKanji(NameEntry *menu)
{
    if (menu->tableMode != 3) {
        return 0;
    }
    int listIndex = menu->kanjiRow;
    if (listIndex < 0) {
        return 0;
    }

    int column = menu->column;
    if (column == 0) {
        return 0;
    }

    int index = (int)(20u * ((unsigned int)menu->tab + menu->kanjiScroll) + column);
    if (index < 0) {
        return 0;
    }
    if ((unsigned char)(g_Pad.btn[PAD_CIRCLE].pressed == PAD_PRESSED) != 1) {
        return 0;
    }

    char *character = 0;
    CharTable_Get((int)menu->kanjiTable, &character, listIndex, index);
    return character;
}

void NameEntry_WriteFamilyNameChar(NameEntry *entry, const char *character)
{
    if (!character)
        return;
    int next = entry->familyCursor + 1;
    if (next == 4)
        entry->edited = 1;
    else if (next > 4)
        return;
    NameEntryParams values;
    Se_Play(SE_ENTER_CHAR);
    values.index = entry->params.index;
    int aI = 0;
    do {
        values.givenName[aI] = entry->params.givenName[aI];
        aI++;
    } while (aI < 12);
    for (int aI = 0; aI <= 11; aI++)
        values.familyName[aI] = entry->params.familyName[aI];
    for (int aI = 0; aI <= 11; ++aI)
        values.nickName[aI] = entry->params.nickName[aI];
    values.tableColumn = entry->params.tableColumn;
    values.tableRow = entry->params.tableRow;
    next = 2 * entry->familyCursor;
    values.familyName[next] = character[0];
    values.familyName[next + 1] = character[1];
    ++entry->familyCursor;
    NameEntry_SetParam((NameEntryView *)&entry->state, (NameRequest *)&values);
}

void NameEntry_WriteGivenNameChar(NameEntry *screen, const char *ch)
{
    NameEntryParams r;
    int i;
    if (!ch)
        return;
    Se_Play(SE_ENTER_CHAR);
    int next = screen->givenCursor + 1;
    if (next >= 5) {
        NameEntryParams full;
        full.index = screen->params.index;
        for (i = 0; i < 12; ++i)
            full.givenName[i] = screen->params.givenName[i];
        for (i = 0; i < 12; ++i)
            full.familyName[i] = screen->params.familyName[i];
        for (i = 0; i < 12; ++i)
            full.nickName[i] = screen->params.nickName[i];
        full.tableColumn = screen->params.tableColumn;
        full.tableRow = screen->params.tableRow;
        char lead = ch[0], trail = ch[1];
        int offset = 3;
        offset *= 2;
        NameEntryParams *fullPtr = &full;
        full.givenName[offset] = lead;
        full.givenName[offset + 1] = trail;
        NameEntry_SetParam((NameEntryView *)&screen->state, (NameRequest *)fullPtr);
        return;
    }
    r.index = screen->params.index;
    for (i = 0; i < 12; ++i)
        r.givenName[i] = screen->params.givenName[i];
    for (i = 0; i < 12; ++i)
        r.familyName[i] = screen->params.familyName[i];
    for (i = 0; i < 12; ++i)
        r.nickName[i] = screen->params.nickName[i];
    r.tableColumn = screen->params.tableColumn;
    r.tableRow = screen->params.tableRow;
    char lead = ch[0], trail = ch[1];
    r.givenName[2 * screen->givenCursor] = lead;
    r.givenName[2 * screen->givenCursor + 1] = trail;
    screen->givenCursor = next;
    NameEntry_SetParam((NameEntryView *)&screen->state, (NameRequest *)&r);
}

void NameEntry_WriteNickChar(NameEntry *screen, const char *ch)
{
    NameEntryParams r;
    int i;
    if (!ch)
        return;
    Se_Play(SE_ENTER_CHAR);
    int next = screen->nickCursor + 1;
    int offset = 6;
    if (next >= 5) {
        NameEntryParams full;
        full.index = screen->params.index;
        for (i = 0; i < 12; ++i)
            full.givenName[i] = screen->params.givenName[i];
        for (i = 0; i < 12; ++i)
            full.familyName[i] = screen->params.familyName[i];
        for (i = 0; i < 12; ++i)
            full.nickName[i] = screen->params.nickName[i];
        full.tableColumn = screen->params.tableColumn;
        full.tableRow = screen->params.tableRow;
        char lead = ch[0], trail = ch[1];
        NameEntryParams *fullPtr = &full;
        full.nickName[offset] = lead;
        full.nickName[1 + offset] = trail;
        NameEntry_SetParam((NameEntryView *)&screen->state, (NameRequest *)fullPtr);
        return;
    }
    r.index = screen->params.index;
    for (i = 0; i < 12; ++i)
        r.givenName[i] = screen->params.givenName[i];
    for (i = 0; i < 12; ++i)
        r.familyName[i] = screen->params.familyName[i];
    for (i = 0; i < 12; ++i)
        r.nickName[i] = screen->params.nickName[i];
    r.tableColumn = screen->params.tableColumn;
    r.tableRow = screen->params.tableRow;
    char lead = ch[0], trail = ch[1];
    r.nickName[2 * screen->nickCursor] = lead;
    r.nickName[2 * screen->nickCursor + 1] = trail;
    screen->nickCursor = next;
    NameEntry_SetParam((NameEntryView *)&screen->state, (NameRequest *)&r);
}

void NameEntry_DeleteFamilyNameChar(NameEntry *screen)
{
    if (screen->familyCursor >= 0) {
        NameEntryParams request;
        int i;
        request.index = screen->params.index;
        for (i = 0; i < 12; ++i)
            request.givenName[i] = screen->params.givenName[i];
        for (i = 0; i < 12; ++i)
            request.familyName[i] = screen->params.familyName[i];
        for (i = 0; i < 12; ++i)
            request.nickName[i] = screen->params.nickName[i];
        request.tableColumn = screen->params.tableColumn;
        request.tableRow = screen->params.tableRow;
        memcpy(&request.familyName[screen->familyCursor * 2], g_NameEntryBlankChar, 2);
        --screen->familyCursor;
        screen->familyCursor = screen->familyCursor < 0 ? 0 : screen->familyCursor;
        NameEntry_SetParam((NameEntryView *)&screen->state, (NameRequest *)&request);
        Se_Play(SE_CANCEL);
    }
}

void NameEntry_DeleteGivenNameChar(NameScreen *screen)
{
    if (screen->last == 0) {
        screen->nextField = 0;
    } else if (screen->last < 0) {
        screen->nextField = 0;
        return;
    }
    {
        NameRequest request;
        int i;
        request.index = screen->request.index;
        for (i = 0; i < 12; ++i)
            request.last[i] = screen->request.last[i];
        for (i = 0; i < 12; ++i)
            request.first[i] = screen->request.first[i];
        for (i = 0; i < 12; ++i)
            request.nick[i] = screen->request.nick[i];
        request.x = screen->request.x;
        request.y = screen->request.y;
        memcpy(&request.last[screen->last * 2], g_NameEntryBlankChar, 2);
        --screen->last;
        if (screen->last < 0) {
            screen->last = 0;
            NameEntry_DeleteFamilyNameChar((NameEntry *)screen);
        } else if (screen->last == 3 && memcmp(&request.last[3], g_NameEntryBlankChar, 2) != 0) {
            memcpy(&request.last[screen->last * 2], g_NameEntryBlankChar, 2);
            --screen->last;
        }
        NameEntry_SetParam((NameEntryView *)screen->state, &request);
        Se_Play(SE_CANCEL);
    }
}

void NameEntry_DeleteNickChar(NameScreen *screen)
{
    if (screen->nick >= 0) {
        NameRequest request;
        int i;
        request.index = screen->request.index;
        for (i = 0; i < 12; ++i)
            request.last[i] = screen->request.last[i];
        for (i = 0; i < 12; ++i)
            request.first[i] = screen->request.first[i];
        for (i = 0; i < 12; ++i)
            request.nick[i] = screen->request.nick[i];
        request.x = screen->request.x;
        request.y = screen->request.y;
        memcpy(&request.nick[screen->nick * 2], g_NameEntryBlankChar, 2);
        --screen->nick;
        if (screen->nick < 0) {
            screen->nick = 0;
        } else if (screen->nick == 3 && memcmp(&request.nick[3], g_NameEntryBlankChar, 2) != 0) {
            memcpy(&request.nick[screen->nick * 2], g_NameEntryBlankChar, 2);
            --screen->nick;
        }
        NameEntry_SetParam((NameEntryView *)screen->state, &request);
        Se_Play(SE_CANCEL);
    }
}

void NameEntry_MoveFamilyNameCursorRight(NameEntry *screen)
{
    int next = screen->familyCursor + 1;
    if (next == 4)
        screen->edited = 1;
    else if (next >= 5)
        return;
    {
        NameEntryParams r;
        int i;
        Se_Play(10);
        r.index = screen->params.index;
        for (i = 0; i < 12; ++i)
            r.givenName[i] = screen->params.givenName[i];
        for (i = 0; i < 12; ++i)
            r.familyName[i] = screen->params.familyName[i];
        for (i = 0; i < 12; ++i)
            r.nickName[i] = screen->params.nickName[i];
        r.tableColumn = screen->params.tableColumn;
        r.tableRow = screen->params.tableRow;
        ++screen->familyCursor;
        NameEntry_SetParam((NameEntryView *)&screen->state, (NameRequest *)&r);
    }
}

void NameEntry_MoveGivenNameCursorRight(NameEntry *screen)
{
    if (screen->givenCursor + 1 < 4) {
        NameEntryParams r;
        int i;
        Se_Play(10);
        r.index = screen->params.index;
        for (i = 0; i < 12; ++i)
            r.givenName[i] = screen->params.givenName[i];
        for (i = 0; i < 12; ++i)
            r.familyName[i] = screen->params.familyName[i];
        for (i = 0; i < 12; ++i)
            r.nickName[i] = screen->params.nickName[i];
        r.tableColumn = screen->params.tableColumn;
        r.tableRow = screen->params.tableRow;
        ++screen->givenCursor;
        NameEntry_SetParam((NameEntryView *)&screen->state, (NameRequest *)&r);
    }
}

void NameEntry_MoveNickCursorRight(NameEntry *screen)
{
    if (screen->nickCursor + 1 < 4) {
        NameEntryParams r;
        int i;
        Se_Play(10);
        r.index = screen->params.index;
        for (i = 0; i < 12; ++i)
            r.givenName[i] = screen->params.givenName[i];
        for (i = 0; i < 12; ++i)
            r.familyName[i] = screen->params.familyName[i];
        for (i = 0; i < 12; ++i)
            r.nickName[i] = screen->params.nickName[i];
        r.tableColumn = screen->params.tableColumn;
        r.tableRow = screen->params.tableRow;
        ++screen->nickCursor;
        NameEntry_SetParam((NameEntryView *)&screen->state, (NameRequest *)&r);
    }
}

void NameEntry_MoveFamilyNameCursorLeft(NameEntry *entry)
{
    int temp_a0;

    if (entry->familyCursor >= 0) {
        Se_Play(0xA);
        temp_a0 = entry->familyCursor - 1;
        entry->familyCursor = temp_a0;
        if (temp_a0 < 0) {
            entry->familyCursor = 0;
        }
    }
}

void NameEntry_MoveGivenNameCursorLeft(NameEntry *entry)
{
    int iVar1;

    if (entry->givenCursor == 0) {
        entry->edited = 0;
    } else if (entry->givenCursor < 0) {
        entry->edited = 0;
        return;
    }
    Se_Play(10);
    iVar1 = entry->givenCursor + -1;
    entry->givenCursor = iVar1;
    if (iVar1 < 0) {
        entry->givenCursor = 0;
        NameEntry_MoveFamilyNameCursorLeft(entry);
    }
}

void NameEntry_MoveNickCursorLeft(NameEntry *entry)
{
    int temp_a0;

    if (entry->nickCursor >= 0) {
        Se_Play(0xA);
        temp_a0 = entry->nickCursor - 1;
        entry->nickCursor = temp_a0;
        if (temp_a0 < 0) {
            entry->nickCursor = 0;
        }
    }
}

typedef struct T {
    int a;
    int b;
} T;

int NameEntry_GetScrollRows(NameEntry *entry)
{
    T t;
    int r = 0;
    t.a = 0;
    t.b = 0;
    if (NameEntry_FindKanjiRow(entry, (const char *)entry->kanjiKey, (unsigned int *)&t) == 1) {
        int v = CharTable_GetRowLength(entry->kanjiTable, t.a);
        if (v >= 100)
            r = v / 20 + (v % 20 > 0) - 5;
    }
    return r;
}

char *NameEntry_GetTabPart(NameEntry *nameEntry, int i)
{
    char *r = 0;
    switch (i) {
    case 0:
        return s_tab_font00;
    case 1:
        return s_tab_font01;
    case 2:
        return s_tab_font02;
    case 3:
        return s_tab_font03;
    case 4:
        r = s_tab_font04;
    }
    return r;
}

void NameEntry_SetDefaultNames(NameScreen *screen)
{
    if (MenuInput_IsSelectPressed(1)) {
        NameRequest request;
        int i;
        request.index = screen->request.index;
        for (i = 0; i < 12; ++i)
            request.last[i] = screen->request.last[i];
        for (i = 0; i < 12; ++i)
            request.first[i] = screen->request.first[i];
        for (i = 0; i < 12; ++i)
            request.nick[i] = screen->request.nick[i];
        request.x = screen->request.x;
        request.y = screen->request.y;
        sprintf(request.last, D_089B847C);
        sprintf(request.first, D_089B8488);
        if (request.index == 0)
            sprintf(request.nick, D_089B8494);
        else
            sprintf(request.nick, D_089B84A0);
        NameEntry_SetParam((NameEntryView *)screen->state, &request);
        NameEntry_SetState((ScreenState *)screen->state, NameEntry_UpdateConfirm_method, 0);
    }
}

struct F2 {
    float x, y;

    void Set(float a, float b)
    {
        x = a;
        y = b;
    }
};

struct P2 {
    int x, y;
};

struct Ent {
    int a, b, id;
};

struct NameEntryView {
    char p[0x44];
    void *vt;
    int files[6];
    char lay[0x60];
    char dialog[0x130];
    char scrollBar[0x90];
    char text[0xC];
    char kanjiTable[0xC];
    int kanjiRow, kanjiScroll, kanjiKey, strings;
    char seq[0x14];
    NameRequest req;
    int pad2E8[2];
    F2 cursorOffset;
    int f2F8[2];
    F2 f300;
    int f308[2];
    P2 cursor, prevCursor, savedCursor;
    int familyCursor, givenCursor, nickCursor, error, f338, tableMode;
    unsigned char edited, tableOpen, scrollLocked;
};

extern "C" {
extern const Ent g_NameEntryTable[70];
}

inline int Length(char ch)
{
    int n = 1;
    unsigned char c = ch;
    if ((c > 0x80 && c < 0xA0) || (c >= 0xE0 && c < 0xFD))
        n = 2;
    return n;
}

enum {
    ONE = 1
};

enum {
    FAIL,
    OK
};

NameEntryView *NameEntry_Init(NameEntryView *s)
{
    Task_Ctor((Task *)s, 0);
    s->vt = NameEntry_vtable;
    NameEntryRes_Ctor(s->files);
    Layout_Init((Layout *)s->lay);
    PopupDialog_Ctor((PopupDialog *)s->dialog);
    ScrollBar_Ctor((ScrollBar *)s->scrollBar);
    FileBuf_Ctor((FileRef *)s->text);
    CharTable_Ctor(s->kanjiTable);
    s->kanjiRow = -1;
    s->kanjiScroll = 0;
    s->kanjiKey = 0;
    s->strings = 0;
    NameEntryState_Ctor((StateOf<NameEntryParams> *)s->seq);
    s->cursorOffset.Set(0.0f, 0.0f);
    s->f300.Set(0.0f, 0.0f);
    P2 z0, z1, z2;
    P2 *q0 = &z0, *q1 = &z1, *q2 = &z2;
    {
        int a = 0;
        int b = 0;
        s->cursor.x = a;
        s->cursor.y = b;
    }
    {
        int a = 0;
        int b = 0;
        s->prevCursor.x = a;
        s->prevCursor.y = b;
    }
    {
        int a = 0;
        int b = 0;
        s->savedCursor.x = a;
        s->savedCursor.y = b;
    }
    s->familyCursor = 0;
    s->givenCursor = 0;
    s->nickCursor = 0;
    s->error = 0;
    s->f338 = 0;
    s->tableMode = 0;
    s->edited = 0;
    s->tableOpen = 0;
    s->scrollLocked = 0;
    NameEntry_LoadAssets((NameEntry *)s);
    Task_AddChild((Task *)g_RootTask, (Task *)s);
    Task_SetPriority((Task *)s, 7);
    Layout_Setup((Layout *)s->lay, 0x401, 0x401, 0x12D, 1, 1);
    Layout_SetPartFlagsNamed((Layout *)s->lay, s_select_base_add, g_PartPulse);
    Layout_SetPartPulseStepNamed((Layout *)s->lay, s_select_base_add, 0x20);
    s->strings = s->files[0];
    FileRef_Set((PopupDialog *)s->text, s->files[1], s->files[2]);
    CharTable_Init((CharTable *)s->kanjiTable, 70);
    for (unsigned int i = 0; i < 70; i++) {
        char *text = (char *)Chunk_Find(s->text, g_NameEntryTable[i].id);
        if (text) {
            int len = strlen(text);
            if (len >= 3) {
                int k;
                int count = 0, used = 0;
                const char *p = text;
                while (len - used != 0) {
                    k = Length(*p);
                    used += k;
                    p += k;
                    count++;
                }
                if (Table_NewRowOrFail((int *)s->kanjiTable, i, count) == 1) {
                    char *q = text;
                    for (int j = 0; j < count; j++) {
                        int k = Length(*q);
                        CharTable_Set((int)s->kanjiTable, &q, i, j);
                        q += k;
                    }
                }
            }
        }
    }
    NameRequest r;
    int i;
    r.index = s->req.index;
    for (i = 0; i < 12; ++i)
        r.last[i] = s->req.last[i];
    for (i = 0; i < 12; ++i)
        r.first[i] = s->req.first[i];
    for (i = 0; i < 12; ++i)
        r.nick[i] = s->req.nick[i];
    r.x = s->req.x;
    r.y = s->req.y;
    for (i = 0; i < 4; i++) {
        memcpy(&r.first[i * 2], g_NameEntryBlankChar, 2);
        memcpy(&r.last[i * 2], g_NameEntryBlankChar, 2);
        memcpy(&r.nick[i * 2], g_NameEntryBlankChar, 2);
    }
    NameEntry_SetParam((NameEntryView *)s->seq, &r);
    ScrollBar_SetupEx((ScrollBar *)s->scrollBar, 101.0f, 0.0f, 0xFFB2E463, 0.0f, 0xFF323800, 0, 8);
    ScrollBar_SetPos(s->scrollBar, g_NameEntryScrollBarPos);
    ScrollBar_SetAdditive((ScrollBar *)s->scrollBar);
    NameEntry_SetState((ScreenState *)s->seq, NameEntry_UpdateOpen_method, 0);
    return s;
}

struct UpdateNameView {
    char p[0x60];
    Layout lay;
    char padC0[0x1E8];
    char seq[0x10];
    int state;
    NameRequest req;
    int pad2E8[2];
    float cursorOffset, cursorOffsetY;
    char r[0x18];
    int cursor;
    char t[0x14];
    int familyCursor, givenCursor, nickCursor, error, f338, tableMode;
    unsigned char edited, tableOpen, scrollLocked;
};

inline bool Hit(int i)
{
    return g_Pad.btn[i].pressed == PAD_PRESSED;
}

inline void Edit(UpdateNameView *menu, bool &first)
{
    if (Hit(11) == 1) {
        if (first)
            NameEntry_DeleteFamilyNameChar((NameEntry *)menu);
        else
            NameEntry_DeleteGivenNameChar((NameScreen *)menu);
    } else if (Hit(6) == 1) {
        if (first)
            NameEntry_MoveFamilyNameCursorLeft((NameEntry *)menu);
        else
            NameEntry_MoveGivenNameCursorLeft((NameEntry *)menu);
    } else if (Hit(7) == 1) {
        if (first)
            NameEntry_MoveFamilyNameCursorRight((NameEntry *)menu);
        else
            NameEntry_MoveGivenNameCursorRight((NameEntry *)menu);
    } else {
        int r = NameEntry_UpdateButtons((NameEntry *)menu, 0, 3);
        if (r) {
            if (r > 0) {
                if (menu->error < 0)
                    NameEntry_SetPhase((ScreenState *)menu->seq, 3);
                else
                    NameEntry_SetPhase((ScreenState *)menu->seq, 4);
            } else {
                NameEntry_SetPhase((ScreenState *)menu->seq, 5);
            }
        }
    }
}

void NameEntry_UpdateName(void *entry)
{
    ((UpdateNameView *)entry)->tableOpen = 1;
    bool first = !((UpdateNameView *)entry)->edited;
    switch (((UpdateNameView *)entry)->state) {
    case 0:
        if (NameEntry_IsPrevState((ScreenState *)(((UpdateNameView *)entry)->seq), NameEntry_UpdateNick_method) == 1 ||
            NameEntry_IsPrevState((ScreenState *)(((UpdateNameView *)entry)->seq), NameEntry_UpdateMessage_method) ==
                1) {
            NameEntry_SetPhase((ScreenState *)(((UpdateNameView *)entry)->seq), 2);
        } else {
            Layout *layout = &((UpdateNameView *)entry)->lay;
            Layout_PlayMotion(layout, 11, 1, 0);
            NameRequest *nameRequest = &((UpdateNameView *)entry)->req;
            if (nameRequest->index == 0)
                Layout_SetPartNamed(layout, s_enter_chara, 0x12D0001);
            else
                Layout_SetPartNamed(layout, s_enter_chara, 0x12D0002);
            Layout_ShowPartNamed(layout, s_select_base_add, 1);
            NameEntry_SetPhase((ScreenState *)(((UpdateNameView *)entry)->seq), 1);
        }
        break;
    case 1:
        if (Layout_IsMotionStop(&((UpdateNameView *)entry)->lay) == 1)
            NameEntry_SetPhase((ScreenState *)(((UpdateNameView *)entry)->seq), 2);
        break;
    case 2:
        if (NameEntry_UpdateCursor((NameEntryView *)((UpdateNameView *)entry)))
            break;
        if (((UpdateNameView *)entry)->tableMode != 3) {
            if (MenuInput_IsCirclePressed(-1) && ((UpdateNameView *)entry)->cursor) {
                if (first)
                    NameEntry_WriteFamilyNameChar((NameEntry *)((UpdateNameView *)entry),
                        NameEntry_GetTableChar(
                            (NameEntry *)((UpdateNameView *)entry), ((UpdateNameView *)entry)->tableMode));
                else
                    NameEntry_WriteGivenNameChar((NameEntry *)((UpdateNameView *)entry),
                        NameEntry_GetTableChar(
                            (NameEntry *)((UpdateNameView *)entry), ((UpdateNameView *)entry)->tableMode));
            } else {
                Edit((UpdateNameView *)entry, first);
            }
        } else {
            char *t = NameEntry_GetPressedKanji((NameEntry *)((UpdateNameView *)entry));
            if (t) {
                if (first)
                    NameEntry_WriteFamilyNameChar((NameEntry *)((UpdateNameView *)entry), t);
                else
                    NameEntry_WriteGivenNameChar((NameEntry *)((UpdateNameView *)entry), t);
            } else {
                Edit((UpdateNameView *)entry, first);
            }
        }
        break;
    case 5: {
        NameRequest *nameRequest = &((UpdateNameView *)entry)->req;
        if (nameRequest->index == 0) {
            Layout_PlayMotion(&((UpdateNameView *)entry)->lay, 1, 1, 1);
            ((UpdateNameView *)entry)->scrollLocked = 1;
        } else {
            Layout_PlayMotion(&((UpdateNameView *)entry)->lay, 4, 1, 1);
            ((UpdateNameView *)entry)->scrollLocked = 1;
        }
        NameEntry_SetPhase((ScreenState *)(((UpdateNameView *)entry)->seq), 6);
        break;
    }
    case 6:
        if (Layout_IsMotionStop(&((UpdateNameView *)entry)->lay) == 1) {
            NameEntry_SetState((ScreenState *)(((UpdateNameView *)entry)->seq), NameEntry_UpdateGender_method, 0);
            ((UpdateNameView *)entry)->tableOpen = 0;
            ((UpdateNameView *)entry)->scrollLocked = 0;
        }
        break;
    case 4:
        NameEntry_SetState((ScreenState *)(((UpdateNameView *)entry)->seq), NameEntry_UpdateNick_method, 0);
        break;
    case 3:
        NameEntry_SetState((ScreenState *)(((UpdateNameView *)entry)->seq), NameEntry_UpdateMessage_method, 0);
        break;
    }
    if (first) {
        ((UpdateNameView *)entry)->cursorOffset = ((UpdateNameView *)entry)->familyCursor * 18.0f;
        ((UpdateNameView *)entry)->cursorOffsetY = 0.0f;
    } else {
        int n = ((UpdateNameView *)entry)->givenCursor;
        if (n >= 4)
            n = 3;
        ((UpdateNameView *)entry)->cursorOffset = n * 18 + 80;
        ((UpdateNameView *)entry)->cursorOffsetY = 0.0f;
    }
}

inline bool Edit(NameEntry *entry)
{
    if (Hit(11) == true) {
        NameEntry_DeleteNickChar((NameScreen *)entry);
        return true;
    }
    if (Hit(7) == true) {
        NameEntry_MoveNickCursorRight(entry);
        return true;
    }
    if (Hit(6) == true) {
        NameEntry_MoveNickCursorLeft(entry);
        return true;
    }
    {
        int k = NameEntry_UpdateButtons(entry, 1, 3);
        if (k) {
            if (k > 0) {
                if (entry->error < 0) {
                    NameEntry_SetPhase(&entry->state, 4);
                } else {
                    Layout_PlayMotion(&entry->layout, 12, 1, 0);
                    NameEntry_SetPhase(&entry->state, 5);
                }
            } else {
                Layout_PlayMotion(&entry->layout, 14, 1, 1);
                NameEntry_SetPhase(&entry->state, 3);
            }
            return true;
        }
        return false;
    }
}

void NameEntry_UpdateNick(NameEntry *menu)
{
    int estate = menu->state.phase;
    switch (estate) {
    case 0:
        if (NameEntry_IsPrevState(&menu->state, NameEntry_UpdateMessage_method) == 1 ||
            NameEntry_IsPrevState(&menu->state, NameEntry_UpdateConfirm_method) == 1) {
            NameEntry_SetPhase(&menu->state, 2);
        } else {
            Layout_PlayMotion(&menu->layout, 14, 1, 0);
            NameEntry_SetPhase(&menu->state, 1);
        }
        break;
    case 1:
        if (Layout_IsMotionStop(&menu->layout) == 1)
            NameEntry_SetPhase(&menu->state, 2);
        break;
    case 2:
        if (NameEntry_UpdateCursor((NameEntryView *)menu))
            break;
        if (menu->tableMode != 3) {
            if (MenuInput_IsCirclePressed(-1) && menu->column) {
                NameEntry_WriteNickChar(menu, NameEntry_GetTableChar(menu, menu->tableMode));
            } else {
                Edit(menu);
            }
        } else {
            char *t = NameEntry_GetPressedKanji(menu);
            if (t) {
                NameEntry_WriteNickChar(menu, t);
            } else {
                Edit(menu);
            }
        }
        break;
    case 3:
        if (Layout_IsMotionStop(&menu->layout) == 1)
            NameEntry_SetState(&menu->state, NameEntry_UpdateName_method, 0);
        break;
    case 4:
        NameEntry_SetState(&menu->state, NameEntry_UpdateMessage_method, 0);
        break;
    case 5:
        if (Layout_IsMotionStop(&menu->layout) == 1)
            NameEntry_SetState(&menu->state, NameEntry_UpdateConfirm_method, 0);
        break;
    }
    int n = menu->nickCursor;
    if (n >= 4)
        n = 3;
    menu->cursorOffset.x = n * 18.0f;
    menu->cursorOffset.y = 0.0f;
    menu->tableOpen = (estate >= 0) & (estate < 5);
}

void NameEntry_UpdateConfirm(NameEntry *nameEntry)
{
    switch ((*(unsigned int *)&nameEntry->state.phase)) {
    case 0:
        Layout *layout = (Layout *)((char *)&nameEntry->layout);
        Layout_ShowPartNamed(layout, s_select_base_add, 0);
        void *t = (void *)StringList_Find(nameEntry->strings, -1);
        char *w = ((char *)&nameEntry->dialog);
        PopupDialog_SetMode((PopupDialog *)w, 4);
        PopupDialog_SetNoPause((PopupDialog *)w, 0);
        PopupDialog_SetLayer((PopupDialog *)w, 1);
        PopupDialog_SetText((PopupDialog *)w, (const char *)t, 0);
        Pos2W v(-96.0f, 35.0f);
        (*(Pos2W *)&nameEntry->dialog.offset) = v;
        PopupDialog_SetHideDim((PopupDialog *)w, 1);
        nameEntry->dialog.yesSound = 4;
        nameEntry->dialog.noSound = 3;
        Layout_PlayMotion(layout, 5, 1, 0);
        NameEntry_SetPhase(&nameEntry->state, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&nameEntry->layout) == 1)
            NameEntry_SetPhase(&nameEntry->state, 2);
        break;
    case 2:
        if (!PopupDialog_IsOpen(&nameEntry->dialog)) {
            if (nameEntry->dialog.choice == 1) {
                Layout_PlayMotion(&nameEntry->layout, 13, 0, 0);
                NameEntry_SetPhase(&nameEntry->state, 4);
            } else {
                NameEntry_SetPhase(&nameEntry->state, 3);
            }
        }
        break;
    case 3:
        char *seq = ((char *)&nameEntry->state);
        NameEntry_SetPhase((ScreenState *)seq, 5);
        NameRequest r = (*(NameRequest *)&nameEntry->params);
        r.x = 1;
        NameEntry_SetParam((NameEntryView *)seq, &r);
        break;
    case 4:
        if (Layout_IsMotionStop(&nameEntry->layout) == 1)
            NameEntry_SetPhase(&nameEntry->state, 5);
        break;
    case 5: {
        NameRequest r = (*(NameRequest *)&nameEntry->params);
        if (r.x) {
            Layout_ShowPartNamed(&nameEntry->layout, s_select_base_add, 0);
            NameEntry_SetState(&nameEntry->state, NameEntry_UpdateFinish_method, 0);
        } else {
            Layout_ShowPartNamed(&nameEntry->layout, s_select_base_add, 1);
            NameEntry_SetState(&nameEntry->state, NameEntry_UpdateNick_method, 0);
        }
        NameEntry_SetParam((NameEntryView *)&nameEntry->state, &r);
        break;
    }
    }
}

struct Names {
    char a[12], b[12], c[12];
};

struct UpdateFinishH {
    void *p;

    UpdateFinishH() {}

    UpdateFinishH(Layout *q) : p(q) {}
};

struct S {
    char p[0x60];
    Layout lay;
    char padC0[0x1E8];
    char seq[0x10];
    int state;
    NameRequest req;
};

inline void Trim(char *s)
{
    int i = strlen(s) - 2;
    while (i >= 0) {
        if (memcmp(s + i, g_NameEntryBlankChar, 2) != 0)
            break;
        s[i] = 0;
        s[i + 1] = 0;
        i -= 2;
    }
}

#define TRIM(s)                                                                                                        \
    for (int i = strlen(s) - 2; i >= 0; i -= 2) {                                                                      \
        if (memcmp(&s[i], g_NameEntryBlankChar, 2) != 0)                                                               \
            break;                                                                                                     \
        s[i] = 0;                                                                                                      \
        s[i + 1] = 0;                                                                                                  \
    }

void NameEntry_UpdateFinish(void *sArg)
{
    S *s = (S *)sArg;
    NameRequest r;
    switch (s->state) {
    case 0:
        Layout_PlayMotion(&s->lay, 6, 0, 0);
        NameEntry_SetPhase((ScreenState *)s->seq, 1);
        break;
    case 1:
        UpdateFinishH l;
        l.p = &s->lay;
        int e = Layout_IsMotionStop((Layout *)l.p);
        Layout *layout = (Layout *)l.p;
        if (e == 1) {
            Layout_SetFlags(layout, g_LayoutHidden);
            NameEntry_SetPhase((ScreenState *)s->seq, 2);
        }
        break;
    case 2:
        r = s->req;
        r.y = 1;
        NameEntry_SetParam((NameEntryView *)s->seq, &r);
        Save *sv = &g_Save;
        Names *nm = (Names *)sv->familyName;
        Save_SetPlayer(r.index);
        TRIM(r.first) TRIM(r.last) TRIM(r.nick) memcpy(nm->a, r.first, 12);
        memcpy(nm->b, r.last, 12);
        memcpy(nm->c, r.nick, 12);
        int idx = r.index != 0;
        sv->playerId = idx;
        switch (idx) {
        case 0:
            sv->costumePart0 = 0;
            sv->costumePart1 = 0;
            sv->costumePart2 = 0;
            sv->glassColor = 0;
            sv->legColor = 0;
            break;
        case 1:
            sv->costumePart0 = 1;
            sv->costumePart1 = 1;
            sv->costumePart2 = 1;
            sv->glassColor = 0;
            sv->legColor = 0;
            break;
        }
        int t = CharaParam_FindIndex(idx);
        MasterParam_Copy(&sv->masterId, t);
        break;
    }
}

inline Pos2W Add(const Pos2W &a, const Pos2W &b)
{
    Pos2W t;
    Vfpu_Vec2Add(&t, &a, &b);
    return t;
}

inline void AddTo(Pos2W &d, const Pos2W &b)
{
    d = Add(d, b);
}

inline void SetRgb(LayoutColor &c, int r, int g, int b)
{
    c.rgba[0] = r;
    c.rgba[1] = g;
    c.rgba[2] = b;
}

inline void AddP(Pos2W *d, const Pos2W *b)
{
    *d = Add(*d, *b);
}

void NameEntry_DrawTable(NameEntry *entry, bool a, void *b)
{
    LayoutColor c = Layout_GetPartColor(&entry->layout, Layout_FindPart(&entry->layout, (int)s_tab_font00));
    unsigned char alpha = c.rgba[3];
    if (!entry->strings)
        return;
    if (!g_NameEntryTableReady0) {
        g_NameEntryTableReady0 = 1;
        g_NameEntryTablePos0.x = 98.0f;
        g_NameEntryTablePos0.y = 0.0f;
    }
    if (!g_NameEntryTableReady1) {
        g_NameEntryTableReady1 = 1;
        g_NameEntryTablePos1.x = 0.0f;
        g_NameEntryTablePos1.y = 21.0f;
    }
    if (!g_NameEntryTableReady2) {
        g_NameEntryTableReady2 = 1;
        g_NameEntryTablePos2.x = 19.0f;
        g_NameEntryTablePos2.y = 19.0f;
    }
    Pos2W p(0.0f, 0.0f);
    Layout_GetPartPos(&entry->layout, Layout_FindPart(&entry->layout, (int)s_font_00_4), (Vec2 *)&p);
    p.y += g_NameEntryTablePos2.y * 0.5f - 1.0f;
    Pos2W q(p.x, p.y);
    int mode = entry->tableMode;
    int cur = entry->column;
    unsigned int idx = 0;
    switch (mode) {
    case 1:
        idx = 19;
        break;
    case 2:
        idx = 38;
        break;
    case 3:
        idx = -1;
        break;
    }
    int sel = -1;
    if (cur > 0)
        sel = entry->tab + (cur - 1) / 5 * 5 + idx;
    if (mode == 0 || mode == 1) {
        LayoutColor k1;
        for (int col = 0; col < 4; col++) {
            int arows = 5;
            if (col >= 3)
                arows = 4;
            for (int r = 0; r < arows; r++) {
                k1.rgba[3] = alpha;
                SetRgb(k1, 255, 255, 255);
                if (sel == idx) {
                    const char *t = StringList_Find(entry->strings, idx++);
                    if (t) {
                        int m = (entry->column - 1) % 5;
                        Pos2W w1(q.x, q.y);
                        char b1[4];
                        b1[0] = 0;
                        b1[1] = 0;
                        b1[2] = 0;
                        b1[3] = 0;
                        for (int j = 0; j < 5; j++) {
                            if (m == j)
                                SetRgb(k1, 13, 48, 72);
                            else
                                SetRgb(k1, 255, 255, 255);
                            b1[0] = t[j * 2];
                            b1[1] = t[j * 2 + 1];
                            Layout_DrawText(&entry->layout, (const Vec2 *)&w1, (const Vec2 *)&g_NameEntryTablePos2, b1,
                                k1.word, 0, 3);
                            w1.x += g_NameEntryTablePos2.x;
                        }
                    }
                } else {
                    const char *t = StringList_Find(entry->strings, idx++);
                    if (t)
                        Layout_DrawText(
                            &entry->layout, (const Vec2 *)&q, (const Vec2 *)&g_NameEntryTablePos2, t, k1.word, 0, 3);
                }
                AddTo(q, g_NameEntryTablePos1);
            }
            AddP(&q, &g_NameEntryTablePos0);
            q.y = p.y;
        }
    } else if (mode == 2) {
        LayoutColor k2;
        for (int col = 0; col < 4; col++) {
            for (int r = 0; r < 5; r++) {
                k2.rgba[3] = alpha;
                SetRgb(k2, 255, 255, 255);
                if (sel == idx) {
                    const char *t = StringList_Find(entry->strings, idx++);
                    if (t) {
                        int m = (entry->column - 1) % 5;
                        Pos2W w2(q.x, q.y);
                        char b2[4];
                        b2[0] = 0;
                        b2[1] = 0;
                        b2[2] = 0;
                        b2[3] = 0;
                        for (int j = 0; 5 > j; j++) {
                            if (j == m)
                                SetRgb(k2, 13, 48, 72);
                            else
                                SetRgb(k2, 255, 255, 255);
                            b2[0] = t[j * 2];
                            b2[1] = t[j * 2 + 1];
                            Layout_DrawText(&entry->layout, (const Vec2 *)&w2, (const Vec2 *)&g_NameEntryTablePos2, b2,
                                k2.word, 0, 3);
                            w2.x += g_NameEntryTablePos2.x;
                        }
                    }
                } else {
                    const char *t = StringList_Find(entry->strings, idx++);
                    if (t)
                        Layout_DrawText(
                            &entry->layout, (const Vec2 *)&q, (const Vec2 *)&g_NameEntryTablePos2, t, k2.word, 0, 3);
                }
                AddTo(q, g_NameEntryTablePos1);
            }
            AddP(&q, &g_NameEntryTablePos0);
            q.y = p.y;
        }
    }
}

void NameEntry_StaticInit(void)
{
    (*(float *)((char *)(&g_NameEntryScrollBarPos) + 0)) = 471.0f;
    (*(float *)((char *)(&g_NameEntryScrollBarPos) + 4)) = 124.0f;
}

extern "C" {
StateOf<NameEntryParams> *NameEntryState_Ctor(StateOf<NameEntryParams> *s)
{
    s->state.current = D_089B84C0;
    s->state.previous = D_089B84C0;
    s->state.phase = 0;
    s->params.index = 0;
    memset(s->params.givenName, 0, sizeof(s->params.givenName));
    memset(s->params.familyName, 0, sizeof(s->params.familyName));
    memset(s->params.nickName, 0, sizeof(s->params.nickName));
    s->params.tableColumn = 0;
    s->params.tableRow = 0;
    return s;
}
}

void NameEntryState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

struct O;
typedef void (O::*Fn)();

void NameEntry_CallState(const void *f, NameEntry *nameEntry)
{
    if (*((const Fn *)f))
        (((O *)nameEntry)->**((const Fn *)f))();
}

void NameEntry_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force)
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

void NameEntry_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    NameEntry_SetStateRef(state, &copy, force);
}

struct PMF {
    int a;
    int b;
};

struct O {
    struct PMF p;
    struct PMF q;
    int c;
};

void NameEntry_RestoreState(void *sArg)
{
    O *s = (O *)sArg;
    struct PMF t = s->p;
    s->p = s->q;
    s->q = t;
    s->c = 0;
}

void NameEntry_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}

bool NameEntry_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}

bool NameEntry_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return NameEntry_StateRefEquals(state, &copy);
}

bool NameEntry_PrevStateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->previous == *method;
}

bool NameEntry_IsPrevState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return NameEntry_PrevStateRefEquals(state, &copy);
}
