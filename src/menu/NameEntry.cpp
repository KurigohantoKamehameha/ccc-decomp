#include "game/layout_part_pos.h"
#include "game/mob.h"
#include "game/vfpu_funcs.h"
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
extern const char s_default_family_name[1];
extern const char s_default_given_name[1];
extern const char s_default_nick_man[1];
extern const char s_default_nick_woman[1];
extern StateOf<NameEntryParams> *NameEntryState_Ctor(StateOf<NameEntryParams> *s);
extern int g_NameEntryTableReady0;
extern int g_NameEntryTableReady1;
extern int g_NameEntryTableReady2;
extern Pos2W g_NameEntryTablePos0;
extern Pos2W g_NameEntryTablePos1;
extern Pos2W g_NameEntryTablePos2;
extern ScreenStateFunc NameEntry_NoState_method;
extern const char s_select_base_add[1], s_enter_chara[1], s_font_00_4[1];
extern const ScreenStateFunc NameEntry_UpdateGender_method, NameEntry_UpdateName_method, NameEntry_UpdateNick_method,
    NameEntry_UpdateConfirm_method, NameEntry_UpdateOpen_method, NameEntry_UpdateMessage_method,
    NameEntry_UpdateFinish_method;
extern const char s_tab_font00[1], s_tab_font01[1], s_tab_font02[1], s_tab_font03[1], s_tab_font04[1];
}

int NameEntry_Open(void)
{
    if (g_NameEntry == 0) {
        g_GameState.flags |= GAME_SCREEN_OPEN;
        NameEntry *entry = 0;
        NameEntry *memory = (NameEntry *)Mem_New(sizeof(NameEntry));
        if (memory) {
            NameEntry_Init(memory);
            entry = memory;
        }
        g_NameEntry = entry;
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

int NameEntry_IsOpen(void)
{
    return (int)g_NameEntry;
}

extern "C" {

extern const char s_select_base_add[1];
extern const ScreenStateFunc NameEntry_UpdateName_method;
extern const ScreenStateFunc NameEntry_UpdateNick_method;

void NameEntry_Update(NameEntry *entry)
{
    NameEntry_CallState(&entry->state, entry);
    NameEntry_UpdateListScroll(entry);
    NameEntry_UpdateTextColors(entry);
    bool show = 0;
    if (NameEntry_IsState(&entry->state, NameEntry_UpdateName_method) ||
        NameEntry_IsState(&entry->state, NameEntry_UpdateNick_method)) {
        NameEntry_SetDefaultNames((NameScreen *)entry);
        if (entry->layout.motion != 14)
            show = 1;
    }
    Layout_ShowPartNamed(&entry->layout, s_select_base_add, show);
    Layout_Update(&entry->layout);
    PopupDialog_Update((SvtSelect *)&entry->dialog);
    ScrollBar_Update(&entry->scrollBar);
    NameEntryParams *params = &entry->params;
    if (params->finished)
        NameEntry_Close();
}
}

extern "C" {
extern const ScreenStateFunc NameEntry_UpdateName_method, NameEntry_UpdateNick_method, NameEntry_UpdateMessage_method;
extern const char s_tab_add[1], s_select_add00[1], s_select_add01[1], s_tab_font00[1];

inline void Tint(NameEntry *entry, const char *part)
{
    LayoutColor partColor = Layout_GetPartColorNamed(&entry->layout, part);
    partColor.rgba[0] = 0xD;
    partColor.rgba[1] = 0x30;
    partColor.rgba[2] = 0x48;
    Layout_SetPartColorNamed(&entry->layout, part, partColor);
}

void NameEntry_Draw(NameEntry *entry)
{
    if (NameEntry_IsState(&entry->state, NameEntry_UpdateName_method) ||
        NameEntry_IsState(&entry->state, NameEntry_UpdateNick_method) ||
        NameEntry_IsState(&entry->state, NameEntry_UpdateMessage_method))
        NameEntry_DrawTable(entry, entry->tableOpen, &entry->cursorOffset);
    LayoutColor unused;
    unused.word = 0;
    LayoutColor base = Layout_GetPartColorNamed(&entry->layout, s_tab_add);
    if (entry->column == 0) {
        LayoutColor shown;
        shown.word = -1;
        shown.rgba[3] = base.rgba[3];
        Layout_SetPartColorNamed(&entry->layout, s_select_add00, shown);
        LayoutColor hidden;
        hidden.word = 0;
        Layout_SetPartColorNamed(&entry->layout, s_select_add01, hidden);
    } else {
        LayoutColor hidden;
        hidden.word = 0;
        Layout_SetPartColorNamed(&entry->layout, s_select_add00, hidden);
        LayoutColor shown;
        shown.word = -1;
        shown.rgba[3] = base.rgba[3];
        Layout_SetPartColorNamed(&entry->layout, s_select_add01, shown);
    }
    const char *hoveredPart = 0;
    if (entry->column == 0)
        hoveredPart = NameEntry_GetTabPart(entry, entry->tab);
    if (hoveredPart)
        Tint(entry, hoveredPart);
    const char *part = NameEntry_GetTabPart(entry, entry->prevTab);
    if (part)
        Tint(entry, part);
    Layout_Draw(&entry->layout);
    PopupDialog_Draw(&entry->dialog);
    int barColor = Layout_GetPartColorNamed(&entry->layout, s_tab_font00).word;
    ScrollBar_SetAlphaFromColor(&entry->scrollBar, barColor);
    ScrollBar_Draw(&entry->scrollBar);
    NameEntry_DrawGender(entry);
    NameEntry_DrawName(entry);
    NameEntry_DrawNick(entry);
}

extern "C" char s_interface_nameentry_msg_bin[1];
extern "C" char s_interface_nameentry_kanji_bin[1];
extern "C" char s_interface_nameentry_ne_all_dat[1];
extern "C" char s_interface_nameentry_0000_mob[1];
extern "C" char s_interface_nameentry_0000_txb[1];

void NameEntry_LoadAssets(NameEntry *entry)
{
    NameEntryRes_Clear(&entry->files);
    entry->files = StringList_Load((char *)&s_interface_nameentry_msg_bin);
    if (FileRef_Load((int)&s_interface_nameentry_kanji_bin, (FileRef *)&entry->kanji, (int)&entry->kanji.size) &&
        LayoutRes_Load((const char *)&s_interface_nameentry_ne_all_dat, 0x401, (int)1) &&
        ResTable_Add((const char *)&s_interface_nameentry_0000_mob, 0x401))
        TexBank_Load((char *)&s_interface_nameentry_0000_txb, 0x12D, 0);
}
}

void NameEntry_Unload(NameEntry *entry)
{
    TexBank_Free(0x12D);
    ResTable_Remove(0x401);
    LayoutRes_Unload(0x401);
    FileRef_Free((FileRef *)&entry->kanji);
    StringList_Free(entry->files);
    NameEntryRes_Release(&entry->files);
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
    int mode = flags;
    char *cur = self;
    if (cur) {
        char *entry = cur;
        H holder(cur, mode);
        cur = NameEntry_vtable;
        ((Scr *)entry)->vtable = cur;
        char *scrollBar = entry + 0x1F0;
        ScrollBar_Release((ScrollBar *)scrollBar);
        cur = holder.self;
        char *charTable = cur + 0x28C;
        CharTable_Clear((CharTable *)charTable);
        cur = holder.self;
        Layout *layout = (Layout *)(cur + 0x60);
        Layout_Release(layout);
        cur = holder.self;
        NameEntry_Unload((NameEntry *)cur);
        cur = holder.self;
        NameEntryState_Dtor(cur + 0x2A8, 2);
        CharTable_Dtor((CharTable *)charTable, 2);
        cur = holder.self;
        FileBuf_Dtor((int)(cur + 0x280), 2);
        ScrollBar_Dtor((ScrollBar *)scrollBar, 2);
        cur = holder.self;
        PopupDialog_Dtor((PopupDialog *)(cur + 0xC0), 2);
        Layout_Delete(layout, 2);
        cur = holder.self;
        NameEntryRes_Dtor(cur + 0x48, 2);
        cur = holder.self;
        Task_Dtor((Task *)cur, 0);
        cur = holder.self;
        mode = holder.flags;
        if (mode & 1)
            Mem_Free(cur);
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

void NameEntry_UpdateMessage(NameEntry *screen)
{
    int step = screen->state.phase;
    screen->cursorOffset.y = 0.0f;
    if (NameEntry_IsPrevState(&screen->state, NameEntry_UpdateName_method)) {
        if (!screen->edited) {
            screen->cursorOffset.x = (float)(screen->familyCursor * 18);
        } else {
            int last = screen->givenCursor;
            if (last >= 4)
                last = 3;
            screen->cursorOffset.x = (float)(last * 18 + 80);
        }
    } else if (NameEntry_IsPrevState(&screen->state, NameEntry_UpdateNick_method) == 1) {
        screen->cursorOffset.x = (float)(screen->nickCursor * 18);
    }
    screen->tableOpen = 1;
    switch (step) {
    case 0: {
        void *entry = (void *)StringList_Find(screen->strings, screen->error);
        PopupDialog_SetMode(&screen->dialog, 1);
        PopupDialog_SetText(&screen->dialog, (const char *)entry, 0);
        Vec2A origin;
        origin.x = 0.0f;
        origin.y = 0.0f;
        screen->dialog.offset = origin;
        NameEntry_SetPhase(&screen->state, 1);
        break;
    }
    case 1:
        if (!PopupDialog_IsOpen(&screen->dialog))
            NameEntry_SetPhase(&screen->state, 2);
        break;
    case 2:
        NameEntry_RestoreState(&screen->state);
        break;
    }
}

extern "C" {

inline bool Off(Pad *self)
{
    return self->btn[1].pressed == 0;
}

int NameEntry_UpdateButtons(NameEntry *entry, int locked, int se)
{
    if (MenuInput_IsCrossPressed(1)) {
        if (entry->column != 0 || entry->tab != 3) {
            entry->column = 0;
            entry->tab = 3;
        } else
            return -1;
    }
    if (Off(&g_Pad) == 1) {
        entry->column = 0;
        entry->tab = 4;
        Se_Play(se);
    }
    entry->error = 0;
    if (MenuInput_IsCirclePressed(-1) && entry->column == 0) {
        if (entry->tab == 4) {
            if (!locked) {
                int err = -1;
                int a = NameEntry_HasFamilyName(entry);
                int b = NameEntry_HasGivenName(entry);
                if (!(a | b))
                    err = -5;
                else {
                    if (!a)
                        err = -3;
                    if (!b)
                        err = -4;
                }
                if (err != -1) {
                    entry->error = err;
                    Se_Play(SE_REFUSED);
                } else
                    Se_Play(se);
            } else {
                if (!NameEntry_HasNick(entry)) {
                    entry->error = -6;
                    Se_Play(SE_REFUSED);
                } else
                    Se_Play(se);
            }
            return 1;
        } else if (entry->tab == 3) {
            Se_Play(SE_CANCEL);
            return -1;
        }
    }
    if (!locked) {
        if (entry->column)
            Layout_PlayMotion(&entry->layout, 7, 0, 0);
        else
            Layout_PlayMotion(&entry->layout, 8, 0, 0);
    } else {
        if (entry->column)
            Layout_PlayMotion(&entry->layout, 9, 0, 0);
        else
            Layout_PlayMotion(&entry->layout, 10, 0, 0);
    }
    return 0;
}
}

bool NameEntry_HasFamilyName(NameEntry *entry)
{
    char *params = (char *)&entry->params;
    return memcmp(params + 16, g_NameEntryBlankName, 8) != 0;
}

bool NameEntry_HasGivenName(NameEntry *entry)
{
    char *params = (char *)&entry->params;
    return memcmp(params + 4, g_NameEntryBlankName, 8) != 0;
}

bool NameEntry_HasNick(NameEntry *entry)
{
    char *params = (char *)&entry->params;
    return memcmp(params + 28, g_NameEntryBlankNick, 8) != 0;
}

void NameEntry_DrawName(NameEntry *menu)
{
    NameEntryParams *label = &menu->params;
    LayoutColor color = Layout_GetPartColorNamed(&menu->layout, g_NameEntryFont02Part);
    const char *name = label->familyName;
    if (name) {
        Pos2W pos(0.0f, 0.0f);
        Layout_ReadPartPos(&menu->layout, g_NameEntryFont02Part, pos);
        pos.y += g_LayoutTextOffsetY;
        Pos2W size(18.0f, 18.0f);
        Layout_DrawText(&menu->layout, (const Vec2 *)&pos, (const Vec2 *)&size, name, color.word, 0, 3);
    }
    const char *value = label->givenName;
    if (value) {
        Pos2W pos(0.0f, 0.0f);
        Layout_ReadPartPos(&menu->layout, g_NameEntryFont02Part, pos);
        pos.x += 80.0f;
        pos.y += g_LayoutTextOffsetY;
        Pos2W size(18.0f, 18.0f);
        Layout_DrawText(&menu->layout, (const Vec2 *)&pos, (const Vec2 *)&size, value, color.word, 0, 3);
    }
}

void NameEntry_DrawNick(NameEntry *menu)
{
    LayoutColor color = Layout_GetPartColorNamed(&menu->layout, g_NameEntryFont03Part);
    NameEntryParams *label = &menu->params;
    const char *text = label->nickName;
    if (text) {
        Pos2W pos(0.0f, 0.0f);
        Layout_ReadPartPos(&menu->layout, g_NameEntryFont03Part, pos);
        pos.y += g_LayoutTextOffsetY;
        Pos2W size(18.0f, 18.0f);
        Layout_DrawText(&menu->layout, (const Vec2 *)&pos, (const Vec2 *)&size, text, color.word, 0, 3);
    }
}

inline const char *GetText(NameEntry *entry, int id)
{
    return StringList_Find(entry->strings, id);
}

void NameEntry_DrawGender(NameEntry *menu)
{
    LayoutColor color = Layout_GetPartColorNamed(&menu->layout, g_NameEntryFont01Part);
    Pos2W pos(0.0f, 0.0f);
    Layout_ReadPartPos(&menu->layout, g_NameEntryFont01Part, pos);
    pos.y += g_LayoutTextOffsetY;
    Pos2W size(19.0f, 19.0f);
    NameEntryParams *params = &menu->params;
    const char *text = GetText(menu, params->index == 0 ? -10 : -11);
    if (text) {
        Layout_DrawText(&menu->layout, (const Vec2 *)&pos, (const Vec2 *)&size, text, color.word, 0, 3);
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
    int column = entry->column;
    int page9 = entry->tab;
    column -= 1;
    if (column < 0)
        return 0;
    int perRow = 5;
    int base = 0;
    int row = column / perRow * perRow + page9;
    bool valid;
    switch (mode) {
    case 0:
        base = 0;
        valid = Lt(row);
        if (!valid)
            return 0;
        break;
    case 1:
        base = 19;
        valid = Lt(row);
        if (!valid)
            return 0;
        break;
    case 2:
        base = 38;
        break;
    case 3:
        return 0;
    }
    char *rowText = (char *)StringList_Find((void *)id, base + row);
    if (!rowText)
        return 0;
    memset(g_NameEntryTableChar, 0, 3);
    int offset = column % perRow * 2;
    if (!(offset < (int)strlen(rowText)))
        return 0;
    char *letter = rowText;
    letter += offset;
    g_NameEntryTableChar[0] = letter[0];
    g_NameEntryTableChar[1] = letter[1];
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
    void *kanjiTable;
    entry->kanjiRow = -1;
    if (key) {
        memset(want, 0, 4);
        want[0] = key[0];
        want[1] = key[1];
        i = 0;
        kanjiTable = entry->kanjiTable;
        while (1) {
            n = CharTable_GetRowCount((CharTable *)kanjiTable);
            j = 0;
            if (n <= i)
                break;
            for (; n = CharTable_GetRowLength(kanjiTable, i), j < n; j++) {
                memset(got, 0, 4);
                s = 0;
                if (CharTable_Get((int)kanjiTable, &s, i, j) == 1) {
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
    values.started = entry->params.started;
    values.finished = entry->params.finished;
    next = 2 * entry->familyCursor;
    values.familyName[next] = character[0];
    values.familyName[next + 1] = character[1];
    ++entry->familyCursor;
    NameEntry_SetParam(&entry->state, (NameRequest *)&values);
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
        full.started = screen->params.started;
        full.finished = screen->params.finished;
        char lead = ch[0], trail = ch[1];
        int offset = 3;
        offset *= 2;
        NameEntryParams *fullPtr = &full;
        full.givenName[offset] = lead;
        full.givenName[offset + 1] = trail;
        NameEntry_SetParam((ScreenState *)&screen->state, (NameRequest *)fullPtr);
        return;
    }
    r.index = screen->params.index;
    for (i = 0; i < 12; ++i)
        r.givenName[i] = screen->params.givenName[i];
    for (i = 0; i < 12; ++i)
        r.familyName[i] = screen->params.familyName[i];
    for (i = 0; i < 12; ++i)
        r.nickName[i] = screen->params.nickName[i];
    r.started = screen->params.started;
    r.finished = screen->params.finished;
    char lead = ch[0], trail = ch[1];
    r.givenName[2 * screen->givenCursor] = lead;
    r.givenName[2 * screen->givenCursor + 1] = trail;
    screen->givenCursor = next;
    NameEntry_SetParam((ScreenState *)&screen->state, (NameRequest *)&r);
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
        full.started = screen->params.started;
        full.finished = screen->params.finished;
        char lead = ch[0], trail = ch[1];
        NameEntryParams *fullPtr = &full;
        full.nickName[offset] = lead;
        full.nickName[1 + offset] = trail;
        NameEntry_SetParam((ScreenState *)&screen->state, (NameRequest *)fullPtr);
        return;
    }
    r.index = screen->params.index;
    for (i = 0; i < 12; ++i)
        r.givenName[i] = screen->params.givenName[i];
    for (i = 0; i < 12; ++i)
        r.familyName[i] = screen->params.familyName[i];
    for (i = 0; i < 12; ++i)
        r.nickName[i] = screen->params.nickName[i];
    r.started = screen->params.started;
    r.finished = screen->params.finished;
    char lead = ch[0], trail = ch[1];
    r.nickName[2 * screen->nickCursor] = lead;
    r.nickName[2 * screen->nickCursor + 1] = trail;
    screen->nickCursor = next;
    NameEntry_SetParam((ScreenState *)&screen->state, (NameRequest *)&r);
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
        request.started = screen->params.started;
        request.finished = screen->params.finished;
        memcpy(&request.familyName[screen->familyCursor * 2], g_NameEntryBlankChar, 2);
        --screen->familyCursor;
        screen->familyCursor = screen->familyCursor < 0 ? 0 : screen->familyCursor;
        NameEntry_SetParam((ScreenState *)&screen->state, (NameRequest *)&request);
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
        NameEntry_SetParam((ScreenState *)screen->state, &request);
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
        NameEntry_SetParam((ScreenState *)screen->state, &request);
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
        r.started = screen->params.started;
        r.finished = screen->params.finished;
        ++screen->familyCursor;
        NameEntry_SetParam((ScreenState *)&screen->state, (NameRequest *)&r);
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
        r.started = screen->params.started;
        r.finished = screen->params.finished;
        ++screen->givenCursor;
        NameEntry_SetParam((ScreenState *)&screen->state, (NameRequest *)&r);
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
        r.started = screen->params.started;
        r.finished = screen->params.finished;
        ++screen->nickCursor;
        NameEntry_SetParam((ScreenState *)&screen->state, (NameRequest *)&r);
    }
}

void NameEntry_MoveFamilyNameCursorLeft(NameEntry *entry)
{
    if (entry->familyCursor >= 0) {
        Se_Play(0xA);
        if (--entry->familyCursor < 0)
            entry->familyCursor = 0;
    }
}

void NameEntry_MoveGivenNameCursorLeft(NameEntry *entry)
{
    int newCursor;

    if (entry->givenCursor == 0) {
        entry->edited = 0;
    } else if (entry->givenCursor < 0) {
        entry->edited = 0;
        return;
    }
    Se_Play(10);
    newCursor = entry->givenCursor + -1;
    entry->givenCursor = newCursor;
    if (newCursor < 0) {
        entry->givenCursor = 0;
        NameEntry_MoveFamilyNameCursorLeft(entry);
    }
}

void NameEntry_MoveNickCursorLeft(NameEntry *entry)
{
    if (entry->nickCursor >= 0) {
        Se_Play(0xA);
        if (--entry->nickCursor < 0)
            entry->nickCursor = 0;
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
        int rowLength = CharTable_GetRowLength(entry->kanjiTable, t.a);
        if (rowLength >= 100)
            r = rowLength / 20 + (rowLength % 20 > 0) - 5;
    }
    return r;
}

const char *NameEntry_GetTabPart(NameEntry *nameEntry, int i)
{
    const char *r = 0;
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
        sprintf(request.last, s_default_family_name);
        sprintf(request.first, s_default_given_name);
        if (request.index == 0)
            sprintf(request.nick, s_default_nick_man);
        else
            sprintf(request.nick, s_default_nick_woman);
        NameEntry_SetParam((ScreenState *)screen->state, &request);
        NameEntry_SetState((ScreenState *)screen->state, NameEntry_UpdateConfirm_method, 0);
    }
}

inline void Set(Vec2A *self, float x, float y)
{
    self->x = x;
    self->y = y;
}

struct P2 {
    int x, y;
};

struct Ent {
    int a, b, id;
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

static inline void FillKanjiTable(NameEntry *nameEntry)
{
    for (unsigned int i = 0; i < 70; i++) {
        char *text = (char *)Chunk_Find(&nameEntry->text, g_NameEntryTable[i].id);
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
                if (Table_NewRowOrFail((int *)nameEntry->kanjiTable, i, count) == 1) {
                    char *q = text;
                    for (int j = 0; j < count; j++) {
                        int k = Length(*q);
                        CharTable_Set((int)nameEntry->kanjiTable, &q, i, j);
                        q += k;
                    }
                }
            }
        }
    }
}

NameEntry *NameEntry_Init(NameEntry *nameEntry)
{
    Task_Ctor((Task *)nameEntry, 0);
    nameEntry->vtable = NameEntry_vtable;
    NameEntryRes_Ctor(&nameEntry->files);
    Layout_Init(&nameEntry->layout);
    PopupDialog_Ctor(&nameEntry->dialog);
    ScrollBar_Ctor(&nameEntry->scrollBar);
    FileBuf_Ctor(&nameEntry->text);
    CharTable_Ctor(nameEntry->kanjiTable);
    nameEntry->kanjiRow = -1;
    nameEntry->kanjiScroll = 0;
    nameEntry->kanjiKey = 0;
    nameEntry->strings = 0;
    NameEntryState_Ctor((StateOf<NameEntryParams> *)&nameEntry->state);
    Set(&nameEntry->cursorOffset, 0.0f, 0.0f);
    Set(&nameEntry->f300, 0.0f, 0.0f);
    P2 unused0, unused1, unused2;
    P2 *unusedPtr0 = &unused0, *unusedPtr1 = &unused1, *unusedPtr2 = &unused2;
    {
        int column = 0;
        int tab = 0;
        nameEntry->column = column;
        nameEntry->tab = tab;
    }
    {
        int column = 0;
        int tab = 0;
        nameEntry->prevColumn = column;
        nameEntry->prevTab = tab;
    }
    {
        int column = 0;
        int tab = 0;
        nameEntry->savedColumn = column;
        nameEntry->savedTab = tab;
    }
    nameEntry->familyCursor = 0;
    nameEntry->givenCursor = 0;
    nameEntry->nickCursor = 0;
    nameEntry->error = 0;
    nameEntry->lastColumn = 0;
    nameEntry->tableMode = 0;
    nameEntry->edited = 0;
    nameEntry->tableOpen = 0;
    nameEntry->scrollLocked = 0;
    NameEntry_LoadAssets(nameEntry);
    Task_AddChild(g_RootTask, (Task *)nameEntry);
    Task_SetPriority((Task *)nameEntry, 7);
    Layout_Setup(&nameEntry->layout, 0x401, 0x401, 0x12D, 1, 1);
    Layout_SetPartFlagsNamed(&nameEntry->layout, s_select_base_add, g_PartPulse);
    Layout_SetPartPulseStepNamed(&nameEntry->layout, s_select_base_add, 0x20);
    nameEntry->strings = (void *)nameEntry->files;
    FileRef_Set((PopupDialog *)&nameEntry->text, (int)nameEntry->kanji.data, nameEntry->kanji.size);
    CharTable_Init((CharTable *)nameEntry->kanjiTable, 70);
    FillKanjiTable(nameEntry);
    NameRequest request;
    int i;
    request.index = nameEntry->params.index;
    for (i = 0; i < 12; ++i)
        request.last[i] = nameEntry->params.givenName[i];
    for (i = 0; i < 12; ++i)
        request.first[i] = nameEntry->params.familyName[i];
    for (i = 0; i < 12; ++i)
        request.nick[i] = nameEntry->params.nickName[i];
    request.x = nameEntry->params.started;
    request.y = nameEntry->params.finished;
    for (i = 0; i < 4; i++) {
        memcpy(&request.first[i * 2], g_NameEntryBlankChar, 2);
        memcpy(&request.last[i * 2], g_NameEntryBlankChar, 2);
        memcpy(&request.nick[i * 2], g_NameEntryBlankChar, 2);
    }
    NameEntry_SetParam(&nameEntry->state, &request);
    ScrollBar_SetupEx(&nameEntry->scrollBar, 101.0f, 0.0f, 0xFFB2E463, 0.0f, 0xFF323800, 0, 8);
    ScrollBar_SetPos(&nameEntry->scrollBar, g_NameEntryScrollBarPos);
    ScrollBar_SetAdditive(&nameEntry->scrollBar);
    NameEntry_SetState(&nameEntry->state, NameEntry_UpdateOpen_method, 0);
    return nameEntry;
}

extern "C" {

extern const ScreenStateFunc NameEntry_UpdateName_method;

void NameEntry_UpdateGender(NameEntry *nameEntry)
{
    switch (nameEntry->state.phase) {
    case 0:
        NameEntry_SetPhase(&nameEntry->state, 1);
        break;
    case 1:
        if (MenuInput_IsCirclePressed(3)) {
            NameEntry_SetPhase(&nameEntry->state, 3);
            NameRequest r = (*(NameRequest *)&nameEntry->params);
            if (r.index == 0)
                Layout_PlayMotion(&nameEntry->layout, 1, 1, 0);
            else
                Layout_PlayMotion(&nameEntry->layout, 4, 1, 0);
        } else if (MenuInput_IsLPressed(0) || MenuInput_IsLeftPressed(0)) {
            NameRequest r = (*(NameRequest *)&nameEntry->params);
            if (r.index == 1) {
                r.index = 0;
                Layout_PlayMotion(&nameEntry->layout, 3, 1, 0);
                NameEntry_SetParam(&nameEntry->state, &r);
                NameEntry_SetPhase(&nameEntry->state, 2);
                Se_Play(SE_CURSOR);
            }
        } else if (MenuInput_IsRPressed(0) || MenuInput_IsRightPressed(0)) {
            NameRequest r = (*(NameRequest *)&nameEntry->params);
            if (r.index == 0) {
                r.index = 1;
                Layout_PlayMotion(&nameEntry->layout, 2, 1, 0);
                NameEntry_SetParam(&nameEntry->state, &r);
                NameEntry_SetPhase(&nameEntry->state, 2);
                Se_Play(SE_CURSOR);
            }
        }
        break;
    case 2: {
        NameRequest r;
        int i;
        r.index = nameEntry->params.index;
        for (i = 0; i < 12; ++i)
            r.last[i] = nameEntry->params.givenName[i];
        for (i = 0; i < 12; ++i)
            r.first[i] = nameEntry->params.familyName[i];
        for (i = 0; i < 12; ++i)
            r.nick[i] = nameEntry->params.nickName[i];
        r.x = nameEntry->params.started;
        r.y = nameEntry->params.finished;
        NameRequest *pr = &r;
        int moved = 0;
        if (MenuInput_IsLPressed(0) || MenuInput_IsLeftPressed(0)) {
            if (r.index == 1) {
                Layout_ReverseMotion(&nameEntry->layout);
                r.index = 0;
                moved = 1;
                Se_Play(SE_CURSOR);
            }
        } else if (MenuInput_IsRPressed(0) || MenuInput_IsRightPressed(0)) {
            if (r.index == 0) {
                Layout_ReverseMotion(&nameEntry->layout);
                moved = 1;
                r.index = moved;
                Se_Play(SE_CURSOR);
            }
        }
        if (!moved && Layout_IsMotionStop(&nameEntry->layout) == 1)
            NameEntry_SetPhase(&nameEntry->state, 1);
        NameEntry_SetParam(&nameEntry->state, &r);
        break;
    }
    case 3:
        if (Layout_IsMotionStop(&nameEntry->layout) == 1)
            NameEntry_SetState(&nameEntry->state, NameEntry_UpdateName_method, 0);
        break;
    }
}
}

inline bool IsPressed(int button)
{
    return g_Pad.btn[button].pressed == PAD_PRESSED;
}

inline void Edit(NameEntry *menu, bool &first)
{
    if (IsPressed(11) == 1) {
        if (first)
            NameEntry_DeleteFamilyNameChar(menu);
        else
            NameEntry_DeleteGivenNameChar((NameScreen *)menu);
    } else if (IsPressed(6) == 1) {
        if (first)
            NameEntry_MoveFamilyNameCursorLeft(menu);
        else
            NameEntry_MoveGivenNameCursorLeft(menu);
    } else if (IsPressed(7) == 1) {
        if (first)
            NameEntry_MoveFamilyNameCursorRight(menu);
        else
            NameEntry_MoveGivenNameCursorRight(menu);
    } else {
        int r = NameEntry_UpdateButtons(menu, 0, 3);
        if (r) {
            if (r > 0) {
                if (menu->error < 0)
                    NameEntry_SetPhase(&menu->state, 3);
                else
                    NameEntry_SetPhase(&menu->state, 4);
            } else {
                NameEntry_SetPhase(&menu->state, 5);
            }
        }
    }
}

void NameEntry_UpdateName(NameEntry *entry)
{
    entry->tableOpen = 1;
    bool first = !entry->edited;
    switch (entry->state.phase) {
    case 0:
        if (NameEntry_IsPrevState(&entry->state, NameEntry_UpdateNick_method) == 1 ||
            NameEntry_IsPrevState(&entry->state, NameEntry_UpdateMessage_method) == 1) {
            NameEntry_SetPhase(&entry->state, 2);
        } else {
            Layout *layout = &entry->layout;
            Layout_PlayMotion(layout, 11, 1, 0);
            NameRequest *nameRequest = (NameRequest *)&entry->params;
            if (nameRequest->index == 0)
                Layout_SetPartNamed(layout, s_enter_chara, 0x12D0001);
            else
                Layout_SetPartNamed(layout, s_enter_chara, 0x12D0002);
            Layout_ShowPartNamed(layout, s_select_base_add, 1);
            NameEntry_SetPhase(&entry->state, 1);
        }
        break;
    case 1:
        if (Layout_IsMotionStop(&entry->layout) == 1)
            NameEntry_SetPhase(&entry->state, 2);
        break;
    case 2:
        if (NameEntry_UpdateCursor(entry))
            break;
        if (entry->tableMode != 3) {
            if (MenuInput_IsCirclePressed(-1) && entry->column) {
                if (first)
                    NameEntry_WriteFamilyNameChar(entry, NameEntry_GetTableChar(entry, entry->tableMode));
                else
                    NameEntry_WriteGivenNameChar(entry, NameEntry_GetTableChar(entry, entry->tableMode));
            } else {
                Edit(entry, first);
            }
        } else {
            char *pressedKanji = NameEntry_GetPressedKanji(entry);
            if (pressedKanji) {
                if (first)
                    NameEntry_WriteFamilyNameChar(entry, pressedKanji);
                else
                    NameEntry_WriteGivenNameChar(entry, pressedKanji);
            } else {
                Edit(entry, first);
            }
        }
        break;
    case 5: {
        NameRequest *nameRequest = (NameRequest *)&entry->params;
        if (nameRequest->index == 0) {
            Layout_PlayMotion(&entry->layout, 1, 1, 1);
            entry->scrollLocked = 1;
        } else {
            Layout_PlayMotion(&entry->layout, 4, 1, 1);
            entry->scrollLocked = 1;
        }
        NameEntry_SetPhase(&entry->state, 6);
        break;
    }
    case 6:
        if (Layout_IsMotionStop(&entry->layout) == 1) {
            NameEntry_SetState(&entry->state, NameEntry_UpdateGender_method, 0);
            entry->tableOpen = 0;
            entry->scrollLocked = 0;
        }
        break;
    case 4:
        NameEntry_SetState(&entry->state, NameEntry_UpdateNick_method, 0);
        break;
    case 3:
        NameEntry_SetState(&entry->state, NameEntry_UpdateMessage_method, 0);
        break;
    }
    if (first) {
        entry->cursorOffset.x = entry->familyCursor * 18.0f;
        entry->cursorOffset.y = 0.0f;
    } else {
        int n = entry->givenCursor;
        if (n >= 4)
            n = 3;
        entry->cursorOffset.x = n * 18 + 80;
        entry->cursorOffset.y = 0.0f;
    }
}

inline bool Edit(NameEntry *entry)
{
    if (IsPressed(11) == true) {
        NameEntry_DeleteNickChar((NameScreen *)entry);
        return true;
    }
    if (IsPressed(7) == true) {
        NameEntry_MoveNickCursorRight(entry);
        return true;
    }
    if (IsPressed(6) == true) {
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
        if (NameEntry_UpdateCursor(menu))
            break;
        if (menu->tableMode != 3) {
            if (MenuInput_IsCirclePressed(-1) && menu->column) {
                NameEntry_WriteNickChar(menu, NameEntry_GetTableChar(menu, menu->tableMode));
            } else {
                Edit(menu);
            }
        } else {
            char *pressedKanji = NameEntry_GetPressedKanji(menu);
            if (pressedKanji) {
                NameEntry_WriteNickChar(menu, pressedKanji);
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
    switch (nameEntry->state.phase) {
    case 0:
        Layout *layout = &nameEntry->layout;
        Layout_ShowPartNamed(layout, s_select_base_add, 0);
        void *t = (void *)StringList_Find(nameEntry->strings, -1);
        char *w = (char *)&nameEntry->dialog;
        PopupDialog_SetMode((PopupDialog *)w, 4);
        PopupDialog_SetNoPause((PopupDialog *)w, 0);
        PopupDialog_SetLayer((PopupDialog *)w, 1);
        PopupDialog_SetText((PopupDialog *)w, (const char *)t, 0);
        Pos2W pos(-96.0f, 35.0f);
        (*(Pos2W *)&nameEntry->dialog.offset) = pos;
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
        char *seq = (char *)&nameEntry->state;
        NameEntry_SetPhase((ScreenState *)seq, 5);
        NameRequest r = (*(NameRequest *)&nameEntry->params);
        r.x = 1;
        NameEntry_SetParam((ScreenState *)seq, &r);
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
        NameEntry_SetParam(&nameEntry->state, &r);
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

#define TRIM(s)                                                                                                        \
    for (int i = strlen(s) - 2; i >= 0; i -= 2) {                                                                      \
        if (memcmp(&s[i], g_NameEntryBlankChar, 2) != 0)                                                               \
            break;                                                                                                     \
        s[i] = 0;                                                                                                      \
        s[i + 1] = 0;                                                                                                  \
    }

void NameEntry_UpdateFinish(NameEntry *entry)
{
    NameRequest r;
    switch (entry->state.phase) {
    case 0:
        Layout_PlayMotion(&entry->layout, 6, 0, 0);
        NameEntry_SetPhase(&entry->state, 1);
        break;
    case 1:
        UpdateFinishH l;
        l.p = &entry->layout;
        int isMotionStop = Layout_IsMotionStop((Layout *)l.p);
        Layout *layout = (Layout *)l.p;
        if (isMotionStop == 1) {
            Layout_SetFlags(layout, g_LayoutHidden);
            NameEntry_SetPhase(&entry->state, 2);
        }
        break;
    case 2:
        r = (*(NameRequest *)&entry->params);
        r.y = 1;
        NameEntry_SetParam(&entry->state, &r);
        Save *save = &g_Save;
        Names *familyName = (Names *)save->familyName;
        Save_SetPlayer(r.index);
        TRIM(r.first) TRIM(r.last) TRIM(r.nick) memcpy(familyName->a, r.first, 12);
        memcpy(familyName->b, r.last, 12);
        memcpy(familyName->c, r.nick, 12);
        int idx = r.index != 0;
        save->playerId = idx;
        switch (idx) {
        case 0:
            save->costumePart0 = 0;
            save->costumePart1 = 0;
            save->costumePart2 = 0;
            save->glassColor = 0;
            save->legColor = 0;
            break;
        case 1:
            save->costumePart0 = 1;
            save->costumePart1 = 1;
            save->costumePart2 = 1;
            save->glassColor = 0;
            save->legColor = 0;
            break;
        }
        int index = CharaParam_FindIndex(idx);
        MasterParam_Copy((MasterParam *)&save->masterId, index);
        break;
    }
}

extern "C" {
struct CursorPair {
    int x, y;
};

extern const char s_tab_add[1];
extern const ScreenStateFunc NameEntry_UpdateMessage_method;
extern int g_NameEntryCursorReady;
extern Vec2 g_NameEntryCursorStep;

inline void SetupBar(NameEntry *entry, float x, float y, float z)
{
    ScrollBar_Setup(&entry->scrollBar, x, y, z, 0xFFB2E463, 0xFF323800);
}

bool NameEntry_UpdateCursor(NameEntry *entry)
{
    if (!NameEntry_IsState(&entry->state, NameEntry_UpdateMessage_method)) {
        if (MenuInput_IsCirclePressed(-1)) {
            if (entry->column == 0) {
                int tab = entry->tab;
                if (tab >= 0 && tab < 3) {
                    entry->tableMode = tab;
                    Vec2WA offset;
                    offset.x = 0.0f;
                    offset.y = tab * 21.0f;
                    Layout_SetPartOffsetNamed(&entry->layout, s_tab_add, (const Vec2 *)&offset);
                    (*(CursorPair *)&entry->prevColumn) = (*(CursorPair *)&entry->column);
                    Se_Play(SE_CONFIRM);
                    SetupBar(entry, 101.0f, 0.0f, 0.0f);
                    return true;
                }
            }
        } else if (MenuInput_IsTrianglePressed(0)) {
            if (entry->tableMode == 3) {
                entry->tableMode = 0;
                (*(CursorPair *)&entry->column) = (*(CursorPair *)&entry->savedColumn);
                SetupBar(entry, 101.0f, 0.0f, 0.0f);
                Se_Play(6);
                return true;
            } else if (entry->tableMode == 0) {
                void *letter = (void *)(entry->kanjiKey = (int)(NameEntry_GetTableChar((NameEntry *)entry, 0)));
                if (letter) {
                    CursorPair found;
                    found.x = 0;
                    found.y = 0;
                    if (NameEntry_FindKanjiRow((NameEntry *)entry, (const char *)letter, (unsigned int *)&found) == 1) {
                        if (!g_NameEntryCursorReady) {
                            g_NameEntryCursorReady = 1;
                            g_NameEntryCursorStep.x = 19.0f;
                            g_NameEntryCursorStep.y = 19.0f;
                        }
                        entry->kanjiScroll = 0;
                        entry->tableMode = 3;
                        int rowLength = CharTable_GetRowLength(entry->kanjiTable, found.x);
                        int rows = rowLength / 20 + (rowLength % 20 > 0);
                        if (rows >= 6)
                            SetupBar(entry, 101.0f, rows * 17.6f, rows);
                        else
                            SetupBar(entry, 101.0f, 0.0f, 0.0f);
                        (*(CursorPair *)&entry->savedColumn) = (*(CursorPair *)&entry->column);
                        entry->column = 1;
                        entry->tab = 0;
                        Se_Play(6);
                        return true;
                    }
                }
                Se_Play(SE_REFUSED);
            }
        } else if (MenuInput_IsCrossPressed(0)) {
            if (entry->tableMode == 3) {
                entry->tableMode = 0;
                (*(CursorPair *)&entry->column) = (*(CursorPair *)&entry->savedColumn);
                SetupBar(entry, 101.0f, 0.0f, 0.0f);
                Se_Play(SE_CANCEL);
                return true;
            }
        }
    }
    return false;
}
}

inline Pos2W Add(const Pos2W &pos, const Pos2W &b)
{
    Pos2W t = Vfpu_Vec2Add(&pos, &b);
    return t;
}

inline void AddTo(Pos2W &pos, const Pos2W &b)
{
    pos = Add(pos, b);
}

inline void SetRgb(LayoutColor &color, int r, int g, int b)
{
    color.rgba[0] = r;
    color.rgba[1] = g;
    color.rgba[2] = b;
}

inline void AddP(Pos2W *delta, const Pos2W *source)
{
    *delta = Add(*delta, *source);
}

static inline void InitTablePositions()
{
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
}

static inline void ClearCharacter(char *text)
{
    text[0] = 0;
    text[1] = 0;
    text[2] = 0;
    text[3] = 0;
}

static inline void MoveToNextColumn(Pos2W &pos, Pos2W &first)
{
    AddP(&pos, &g_NameEntryTablePos0);
    pos.y = first.y;
}

static inline void CopyCharacter(char *character, const char *text, int i)
{
    character[0] = text[i * 2];
    character[1] = text[i * 2 + 1];
}

void NameEntry_DrawTable(NameEntry *entry, bool unusedOpen, void *unusedOffset)
{
    LayoutColor partColor = Layout_GetPartColor(&entry->layout, Layout_FindPart(&entry->layout, s_tab_font00));
    unsigned char alpha = partColor.rgba[3];
    if (!entry->strings)
        return;
    InitTablePositions();
    Pos2W tablePos(0.0f, 0.0f);
    Layout_GetPartPos(&entry->layout, Layout_FindPart(&entry->layout, s_font_00_4), (Vec2 *)&tablePos);
    tablePos.y += g_NameEntryTablePos2.y * 0.5f - 1.0f;
    Pos2W rowPos(tablePos.x, tablePos.y);
    int mode = entry->tableMode;
    int column = entry->column;
    unsigned int index = 0;
    switch (mode) {
    case 1:
        index = 19;
        break;
    case 2:
        index = 38;
        break;
    case 3:
        index = -1;
        break;
    }
    int selected = -1;
    if (column > 0)
        selected = entry->tab + (column - 1) / 5 * 5 + index;
    if (mode == 0 || mode == 1) {
        LayoutColor color1;
        for (int block = 0; block < 4; block++) {
            int rowCount = 5;
            if (block >= 3)
                rowCount = 4;
            for (int row = 0; row < rowCount; row++) {
                color1.rgba[3] = alpha;
                SetRgb(color1, 255, 255, 255);
                if (selected == index) {
                    const char *text = StringList_Find(entry->strings, index++);
                    if (text) {
                        int letterIndex = (entry->column - 1) % 5;
                        Pos2W letterPos1(rowPos.x, rowPos.y);
                        char letter1[4];
                        ClearCharacter(letter1);
                        for (int k = 0; k < 5; k++) {
                            if (letterIndex == k)
                                SetRgb(color1, 13, 48, 72);
                            else
                                SetRgb(color1, 255, 255, 255);
                            CopyCharacter(letter1, text, k);
                            Layout_DrawText(&entry->layout, (const Vec2 *)&letterPos1,
                                (const Vec2 *)&g_NameEntryTablePos2, letter1, color1.word, 0, 3);
                            letterPos1.x += g_NameEntryTablePos2.x;
                        }
                    }
                } else {
                    const char *text = StringList_Find(entry->strings, index++);
                    if (text)
                        Layout_DrawText(&entry->layout, (const Vec2 *)&rowPos, (const Vec2 *)&g_NameEntryTablePos2,
                            text, color1.word, 0, 3);
                }
                AddTo(rowPos, g_NameEntryTablePos1);
            }
            MoveToNextColumn(rowPos, tablePos);
        }
    } else if (mode == 2) {
        LayoutColor color2;
        for (int block = 0; block < 4; block++) {
            for (int row = 0; row < 5; row++) {
                color2.rgba[3] = alpha;
                SetRgb(color2, 255, 255, 255);
                if (selected == index) {
                    const char *text = StringList_Find(entry->strings, index++);
                    if (text) {
                        int letterIndex = (entry->column - 1) % 5;
                        Pos2W letterPos2(rowPos.x, rowPos.y);
                        char letter2[4];
                        ClearCharacter(letter2);
                        for (int k = 0; 5 > k; k++) {
                            if (k == letterIndex)
                                SetRgb(color2, 13, 48, 72);
                            else
                                SetRgb(color2, 255, 255, 255);
                            CopyCharacter(letter2, text, k);
                            Layout_DrawText(&entry->layout, (const Vec2 *)&letterPos2,
                                (const Vec2 *)&g_NameEntryTablePos2, letter2, color2.word, 0, 3);
                            letterPos2.x += g_NameEntryTablePos2.x;
                        }
                    }
                } else {
                    const char *text = StringList_Find(entry->strings, index++);
                    if (text)
                        Layout_DrawText(&entry->layout, (const Vec2 *)&rowPos, (const Vec2 *)&g_NameEntryTablePos2,
                            text, color2.word, 0, 3);
                }
                AddTo(rowPos, g_NameEntryTablePos1);
            }
            MoveToNextColumn(rowPos, tablePos);
        }
    }
}

void NameEntry_StaticInit(void)
{
    ((Vec2 *)&g_NameEntryScrollBarPos)->x = 471.0f;
    ((Vec2 *)&g_NameEntryScrollBarPos)->y = 124.0f;
}

extern "C" {
StateOf<NameEntryParams> *NameEntryState_Ctor(StateOf<NameEntryParams> *s)
{
    s->state.current = NameEntry_NoState_method;
    s->state.previous = NameEntry_NoState_method;
    s->state.phase = 0;
    s->params.index = 0;
    memset(s->params.givenName, 0, sizeof(s->params.givenName));
    memset(s->params.familyName, 0, sizeof(s->params.familyName));
    memset(s->params.nickName, 0, sizeof(s->params.nickName));
    s->params.started = 0;
    s->params.finished = 0;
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

void NameEntry_CallState(const void *state, NameEntry *nameEntry)
{
    if (*((const Fn *)state))
        (((O *)nameEntry)->**((const Fn *)state))();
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

void NameEntry_RestoreState(void *stateArg)
{
    O *state = (O *)stateArg;
    struct PMF saved = state->p;
    state->p = state->q;
    state->q = saved;
    state->c = 0;
}

void NameEntry_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}

inline bool Same(const NameRequest *nameRequest, const NameRequest *b)
{
    return nameRequest == b;
}

inline bool Diff(const NameRequest *nameRequest, const NameRequest *other)
{
    return !Same(nameRequest, other);
}

void NameEntry_SetParam(ScreenState *state, NameRequest *nameRequest)
{
    NameRequest *c = (NameRequest *)(state + 1);
    if (Diff(nameRequest, c))
        *c = *nameRequest;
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
