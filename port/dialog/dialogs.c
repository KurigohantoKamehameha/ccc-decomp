// The PSP's own dialogs: the list of saves, messages, and the data install, which only says that nothing is to be done.
#include "game/msg_dialog.h"
#include "game/save_data_params.h"
#include "game/utility_status.h"

#include "../compat/turn.h"
#include "../language.h"
#include "../platform/buttons.h"
#include "../psp/kernel.h"
#include "overlay.h"
#include "save_file.h"
#include "small_picture.h"

#include <stdio.h>
#include <string.h>

#define SCREEN_WIDTH 480
#define SCREEN_HEIGHT 272
#define SLOT_NAME 20
#define MAX_SLOTS 102
#define ROWS 7
#define ROW_HEIGHT 30
#define LIST_TOP 34
#define LIST_WIDTH 254
#define PICTURE_WIDTH 192
#define PICTURE_HEIGHT 108
#define MESSAGE_TOP 96
#define YES_LEFT 150
#define NO_LEFT 250
#define ANSWER_WIDTH 80
#define ANSWER_HEIGHT 20
#define REPEAT_AFTER 24
#define REPEAT_EVERY 5

#define COLOR_SHADE 0xD0180C08
#define COLOR_BAR 0xFF4A2A18
#define COLOR_ROW 0xA0402818
#define COLOR_ROW_CHOSEN 0xFFA06030
#define COLOR_BOX 0xF8301C10
#define COLOR_TEXT 0xFFFFFFFF
#define COLOR_FAINT 0xFFC0B0A8

enum {
    RESULT_DONE = 0,
    RESULT_CANCELLED = 1,
    RESULT_NO_DATA = (int)0x80110307,
    RESULT_LOAD_FAILED = (int)0x80110306,
    RESULT_SAVE_FAILED = (int)0x80110388,
    RESULT_DELETE_FAILED = (int)0x80110348
};

enum {
    BUTTON_YES = 1,
    BUTTON_NO = 2,
    BUTTON_BACK = 3
};

typedef enum TextId {
    TEXT_SAVE,
    TEXT_LOAD,
    TEXT_DELETE,
    TEXT_NEW,
    TEXT_AUTO,
    TEXT_QUICK,
    TEXT_ASK_SAVE,
    TEXT_ASK_REPLACE,
    TEXT_ASK_LOAD,
    TEXT_ASK_DELETE,
    TEXT_SAVED,
    TEXT_DELETED,
    TEXT_NO_DATA,
    TEXT_SAVE_FAILED,
    TEXT_LOAD_FAILED,
    TEXT_DELETE_FAILED,
    TEXT_NO_INSTALL,
    TEXT_YES,
    TEXT_NO,
    TEXT_KEYS_LIST,
    TEXT_KEYS_ASK,
    TEXT_KEYS_TELL,
    TEXT_COUNT
} TextId;

static const char *const s_Texts[TEXT_COUNT][LANGUAGE_COUNT] = {
    [TEXT_SAVE] = {"セーブ", "Save", "存档"},
    [TEXT_LOAD] = {"ロード", "Load", "读档"},
    [TEXT_DELETE] = {"削除", "Delete", "删除"},
    [TEXT_NEW] = {"新しいデータ", "New data", "新存档"},
    [TEXT_AUTO] = {"オートセーブ", "Autosave", "自动存档"},
    [TEXT_QUICK] = {"クイックセーブ", "Quick save", "快速存档"},
    [TEXT_ASK_SAVE] = {"ここにセーブしますか？", "Save here?", "要存档到这里吗？"},
    [TEXT_ASK_REPLACE] = {"このデータに上書きしますか？", "Replace this data?", "要覆盖这个存档吗？"},
    [TEXT_ASK_LOAD] = {"このデータをロードしますか？", "Load this data?", "要读取这个存档吗？"},
    [TEXT_ASK_DELETE] = {"このデータを削除しますか？", "Delete this data?", "要删除这个存档吗？"},
    [TEXT_SAVED] = {"セーブしました。", "Saved.", "已存档。"},
    [TEXT_DELETED] = {"削除しました。", "Deleted.", "已删除。"},
    [TEXT_NO_DATA] = {"データがありません。", "There is no data.", "没有存档。"},
    [TEXT_SAVE_FAILED] = {"セーブできませんでした。", "Could not save.", "存档失败。"},
    [TEXT_LOAD_FAILED] = {"ロードできませんでした。\nデータがこわれています。", "Could not load.\nThe data is damaged.", "读档失败。\n存档已损坏。"},
    [TEXT_DELETE_FAILED] = {"削除できませんでした。", "Could not delete.", "删除失败。"},
    [TEXT_NO_INSTALL] = {"データはすでにインストールされています。", "The data is already installed.", "数据已经安装好了。"},
    [TEXT_YES] = {"はい", "Yes", "是"},
    [TEXT_NO] = {"いいえ", "No", "否"},
    [TEXT_KEYS_LIST] = {"○ 決定　× 戻る", "○ Choose  × Back", "○ 确定　× 返回"},
    [TEXT_KEYS_ASK] = {"○ 決定　× 戻る", "○ Choose  × Back", "○ 确定　× 返回"},
    [TEXT_KEYS_TELL] = {"○ 決定", "○ OK", "○ 确定"},
};

typedef enum Step {
    STEP_LIST,
    STEP_ASK,
    STEP_TELL
} Step;

typedef struct Slot {
    char name[SLOT_NAME];
    int isUsed;
    SaveInfo info;
} Slot;

// Only one dialog can be open at a time, as on the PSP.
static int s_Status;
static Step s_Step;
// Either one of our own texts, or one of the game's when s_GameMessage is set
static TextId s_Message;
static char s_GameMessage[0x200];
static int s_HasNo;
static int s_IsNoChosen;
static unsigned int s_OldButtons;
static int s_HeldSince;
static int s_Repeats;

static SaveDataParams *s_Save;
static MsgDialogParam *s_Dialog;
static int *s_InstallResult;
static Slot s_Slots[MAX_SLOTS];
static int s_SlotCount;
static int s_Chosen;
static int s_Top;
static int s_ResultAfter;
// The picture of the chosen save. Rows below the picture stay black, because the renderer reads a square.
static uint16_t s_Picture[SMALL_WIDTH * SMALL_WIDTH];
static int s_PictureOf;
static int s_HasPicture;

static const char *GetText(TextId id)
{
    return s_Texts[id][Language_Get()];
}

static void Open(void)
{
    PlatformPad pad;
    Platform_ReadPad(&pad);
    s_Status = UTILITY_STARTING;
    // What is held now belongs to the menu before.
    s_OldButtons = pad.buttons;
    s_Save = 0;
    s_Dialog = 0;
    s_InstallResult = 0;
}

// The states move on by themselves around the time in which the window is open.
static int GetStatus(void)
{
    const int status = s_Status;
    if (status == UTILITY_STARTING)
        s_Status = UTILITY_RUNNING;
    else if (status == UTILITY_FINISHED)
        s_Status = UTILITY_NONE;
    return status;
}

static int ShutDown(void)
{
    s_Status = UTILITY_FINISHED;
    return 0;
}

static void ShowMessage(Step step, TextId text)
{
    s_Step = step;
    s_HasNo = step == STEP_ASK;
    s_IsNoChosen = 0;
    s_Message = text;
    s_GameMessage[0] = 0;
}

static void Tell(TextId text, int result)
{
    s_ResultAfter = result;
    ShowMessage(STEP_TELL, text);
}

static unsigned int ReadPresses(void)
{
    PlatformPad pad;
    unsigned int pressed;
    const int now = Kernel_GetVblankCount();
    Platform_ReadPad(&pad);
    pressed = pad.buttons & ~s_OldButtons;
    if (pad.buttons != s_OldButtons) {
        s_HeldSince = now;
        s_Repeats = 0;
    } else if (now - s_HeldSince >= REPEAT_AFTER + s_Repeats * REPEAT_EVERY) {
        s_Repeats++;
        pressed |= pad.buttons & PAD_DIRECTIONS;
    }
    s_OldButtons = pad.buttons;
    return pressed;
}

static int IsClicked(const PlatformPointer *pointer, unsigned int pressed)
{
    return pointer->isPressed && pressed & PAD_CIRCLE;
}

// Returns whether the mouse was moved or clicked. What it points at counts only then, so that the keys work as well.
static int ReadPointer(PlatformPointer *pointer, unsigned int pressed)
{
    static PlatformPointer last;
    int isUsed;
    Platform_GetPointer(pointer);
    isUsed = pointer->isThere && ((last.isThere && (pointer->x != last.x || pointer->y != last.y)) || IsClicked(pointer, pressed));
    last = *pointer;
    return isUsed;
}

static void DrawMessage(void)
{
    const int size = 14;
    const int top = MESSAGE_TOP;
    char lines[sizeof(s_GameMessage)];
    char *line = lines;
    int y = top + 16;
    Overlay_Fill(60, top, 360, 80, COLOR_BOX);
    snprintf(lines, sizeof(lines), "%s", s_GameMessage[0] ? s_GameMessage : GetText(s_Message));
    while (line) {
        char *next = strchr(line, '\n');
        int width;
        if (next)
            *next++ = 0;
        width = Overlay_GetTextWidth(size, line);
        width = width > 340 ? 340 : width;
        y += Overlay_Text((SCREEN_WIDTH - width) / 2, y, 341, 60, size, COLOR_TEXT, line) * (size + 3);
        line = next;
    }
    if (s_HasNo) {
        int i;
        for (i = 0; i < 2; i++) {
            const char *text = GetText(i ? TEXT_NO : TEXT_YES);
            const int x = i ? NO_LEFT : YES_LEFT;
            Overlay_Fill(x, top + 54, ANSWER_WIDTH, ANSWER_HEIGHT, i == s_IsNoChosen ? COLOR_ROW_CHOSEN : COLOR_ROW);
            Overlay_Text(x + (80 - Overlay_GetTextWidth(size, text)) / 2, top + 57, 80, 20, size, COLOR_TEXT, text);
        }
    }
}

static void DrawKeys(TextId id)
{
    const char *text = GetText(id);
    Overlay_Fill(0, SCREEN_HEIGHT - 20, SCREEN_WIDTH, 20, COLOR_BAR);
    Overlay_Text(SCREEN_WIDTH - 12 - Overlay_GetTextWidth(12, text), SCREEN_HEIGHT - 17, 300, 16, 12, COLOR_TEXT, text);
}

static const char *GetName(const Slot *slot)
{
    if (!strcmp(slot->name, SAVE_SLOT_AUTO))
        return GetText(TEXT_AUTO);
    if (!strcmp(slot->name, SAVE_SLOT_QUICK))
        return GetText(TEXT_QUICK);
    return slot->isUsed ? slot->info.title : GetText(TEXT_NEW);
}

static void ReadPicture(void)
{
    if (s_PictureOf == s_Chosen)
        return;
    s_PictureOf = s_Chosen;
    s_HasPicture = s_Slots[s_Chosen].isUsed && SaveFile_ReadPicture(s_Save->gameName, s_Slots[s_Chosen].name, s_Picture);
}

static void DrawList(void)
{
    const TextId mode = s_Save->mode == SAVE_DATA_LIST_SAVE     ? TEXT_SAVE
                        : s_Save->mode == SAVE_DATA_LIST_DELETE ? TEXT_DELETE
                                                                : TEXT_LOAD;
    char text[64];
    int i;
    Overlay_Fill(0, 0, SCREEN_WIDTH, 26, COLOR_BAR);
    Overlay_Text(10, 5, 120, 20, 16, COLOR_TEXT, GetText(mode));
    if (!s_SlotCount)
        return;
    snprintf(text, sizeof(text), "%d/%d", s_Chosen + 1, s_SlotCount);
    Overlay_Text(SCREEN_WIDTH - 12 - Overlay_GetTextWidth(12, text), 7, 100, 16, 12, COLOR_FAINT, text);
    for (i = s_Top; i < s_SlotCount && i < s_Top + ROWS; i++) {
        const Slot *slot = &s_Slots[i];
        const PlatformDate *date = &slot->info.date;
        const int y = LIST_TOP + (i - s_Top) * ROW_HEIGHT;
        const char *number = slot->name + strcspn(slot->name, "0123456789");
        Overlay_Fill(8, y, LIST_WIDTH, ROW_HEIGHT - 2, i == s_Chosen ? COLOR_ROW_CHOSEN : COLOR_ROW);
        Overlay_Text(14, y + 7, 30, 16, 14, COLOR_FAINT, number);
        Overlay_Text(38, y + 2, LIST_WIDTH - 34, 14, 12, slot->isUsed ? COLOR_TEXT : COLOR_FAINT,
            GetName(slot));
        if (slot->isUsed && date->year) {
            snprintf(text, sizeof(text), "%04d/%02d/%02d %02d:%02d", date->year, date->month, date->day, date->hour,
                date->minute);
            Overlay_Text(38, y + 16, LIST_WIDTH - 34, 12, 10, COLOR_FAINT, text);
        }
    }
    Overlay_Fill(LIST_WIDTH + 14, LIST_TOP, SCREEN_WIDTH - LIST_WIDTH - 22, ROWS * ROW_HEIGHT - 2, COLOR_ROW);
    if (s_Slots[s_Chosen].isUsed) {
        const int x = LIST_WIDTH + 20;
        const int width = SCREEN_WIDTH - LIST_WIDTH - 34;
        const int lines = Overlay_Text(x, LIST_TOP + 6, width, 60, 12, COLOR_TEXT, s_Slots[s_Chosen].info.title);
        int top = LIST_TOP + 14 + lines * 15;
        ReadPicture();
        if (s_HasPicture) {
            Overlay_Picture(x, top, PICTURE_WIDTH, PICTURE_HEIGHT, s_Picture, SMALL_WIDTH, SMALL_HEIGHT);
            top += PICTURE_HEIGHT + 6;
        }
        Overlay_Text(x, top, width, LIST_TOP + ROWS * ROW_HEIGHT - top - 4, 12, COLOR_FAINT, s_Slots[s_Chosen].info.detail);
    }
}

static void CloseSave(int result)
{
    s_Save->result = result;
    s_Status = UTILITY_QUIT;
}

static void RunSave(void)
{
    Slot *slot = &s_Slots[s_Chosen];
    snprintf(s_Save->saveName, sizeof(s_Save->saveName), "%s", slot->name);
    if (s_Save->mode == SAVE_DATA_LIST_SAVE) {
        SaveInfo info;
        int isWritten;
        memcpy(info.title, s_Save->saveTitle, sizeof(info.title));
        memcpy(info.detail, s_Save->detail, sizeof(info.detail));
        Platform_GetLocalDate(&info.date);
        Turn_Save(REF_GET(s_Save->dataBuf));
        isWritten = SaveFile_Write(s_Save->gameName, slot->name, &info, REF_GET(s_Save->dataBuf), s_Save->dataSize,
            strcmp(slot->name, "SYSTEM") ? SmallPicture_Get() : 0);
        Turn_Save(REF_GET(s_Save->dataBuf));
        if (isWritten)
            Tell(TEXT_SAVED, RESULT_DONE);
        else
            Tell(TEXT_SAVE_FAILED, RESULT_SAVE_FAILED);
    } else if (s_Save->mode == SAVE_DATA_LIST_DELETE) {
        if (SaveFile_Remove(s_Save->gameName, slot->name))
            Tell(TEXT_DELETED, RESULT_DONE);
        else
            Tell(TEXT_DELETE_FAILED, RESULT_DELETE_FAILED);
    } else if (!s_Save->dataBuf || SaveFile_Read(s_Save->gameName, slot->name, REF_GET(s_Save->dataBuf), s_Save->dataBufSize)) {
        // Without a buffer the game only asks whether there is a save.
        if (s_Save->dataBuf)
            Turn_Save(REF_GET(s_Save->dataBuf));
        CloseSave(RESULT_DONE);
    } else {
        Tell(TEXT_LOAD_FAILED, RESULT_LOAD_FAILED);
    }
}

static void UpdateList(unsigned int pressed)
{
    int to = s_Chosen;
    PlatformPointer pointer;
    if (ReadPointer(&pointer, pressed)) {
        const int row = pointer.y < LIST_TOP ? ROWS : (int)(pointer.y - LIST_TOP) / ROW_HEIGHT;
        if (pointer.x < 8 + LIST_WIDTH && row < ROWS && s_Top + row < s_SlotCount)
            s_Chosen = to = s_Top + row;
        else if (IsClicked(&pointer, pressed))
            pressed &= ~PAD_CIRCLE;
    }
    if (pressed & PAD_CROSS) {
        CloseSave(RESULT_CANCELLED);
        return;
    }
    if (pressed & PAD_CIRCLE) {
        const TextId question = s_Save->mode == SAVE_DATA_LIST_DELETE ? TEXT_ASK_DELETE
                                : s_Save->mode == SAVE_DATA_LIST_LOAD ? TEXT_ASK_LOAD
                                : s_Slots[s_Chosen].isUsed            ? TEXT_ASK_REPLACE
                                                                      : TEXT_ASK_SAVE;
        ShowMessage(STEP_ASK, question);
        return;
    }
    if (pressed & (PAD_UP | PAD_DOWN))
        to = (to + (pressed & PAD_UP ? s_SlotCount - 1 : 1)) % s_SlotCount;
    else if (pressed & PAD_LEFT)
        to = to < ROWS ? 0 : to - ROWS;
    else if (pressed & PAD_RIGHT)
        to = to + ROWS < s_SlotCount ? to + ROWS : s_SlotCount - 1;
    s_Chosen = to;
    if (to < s_Top)
        s_Top = to;
    else if (to >= s_Top + ROWS)
        s_Top = to - ROWS + 1;
}

// Returns the button that ends the message, or 0.
static int UpdateMessage(unsigned int pressed, int canCancel)
{
    PlatformPointer pointer;
    if (ReadPointer(&pointer, pressed) && s_HasNo) {
        const int isInside = pointer.y >= MESSAGE_TOP + 54 && pointer.y < MESSAGE_TOP + 54 + ANSWER_HEIGHT;
        if (isInside && pointer.x >= YES_LEFT && pointer.x < YES_LEFT + ANSWER_WIDTH)
            s_IsNoChosen = 0;
        else if (isInside && pointer.x >= NO_LEFT && pointer.x < NO_LEFT + ANSWER_WIDTH)
            s_IsNoChosen = 1;
        else if (IsClicked(&pointer, pressed))
            pressed &= ~PAD_CIRCLE;
    }
    if (s_HasNo && pressed & (PAD_LEFT | PAD_RIGHT))
        s_IsNoChosen = !s_IsNoChosen;
    if (pressed & PAD_CIRCLE)
        return s_IsNoChosen ? BUTTON_NO : BUTTON_YES;
    return pressed & PAD_CROSS && canCancel ? BUTTON_BACK : 0;
}

static int CompareDates(const PlatformDate *a, const PlatformDate *b)
{
    const int first[6] = {a->year, a->month, a->day, a->hour, a->minute, a->second};
    const int second[6] = {b->year, b->month, b->day, b->hour, b->minute, b->second};
    int i;
    for (i = 0; i < 6; i++) {
        if (first[i] != second[i])
            return first[i] - second[i];
    }
    return 0;
}

// The places of the port can be loaded and deleted, but only the port saves there.
static void AddOwnSlot(const char *name)
{
    Slot *slot = &s_Slots[s_SlotCount];
    memset(slot, 0, sizeof(*slot));
    snprintf(slot->name, sizeof(slot->name), "%s", name);
    slot->isUsed = SaveFile_ReadInfo(SAVE_GAME, name, &slot->info);
    s_SlotCount += slot->isUsed;
}

static void FindSlots(void)
{
    const char *name = REF_GET(s_Save->saveNameList);
    int latest = -1;
    int i;
    s_SlotCount = s_Chosen = s_Top = 0;
    s_PictureOf = -1;
    if (s_Save->mode != SAVE_DATA_LIST_SAVE && !strcmp(s_Save->gameName, SAVE_GAME)) {
        AddOwnSlot(SAVE_SLOT_AUTO);
        AddOwnSlot(SAVE_SLOT_QUICK);
    }
    for (i = 0; i < s_SlotCount; i++) {
        if (latest < 0 || CompareDates(&s_Slots[i].info.date, &s_Slots[latest].info.date) > 0)
            latest = i;
    }
    for (; s_SlotCount < MAX_SLOTS && name[0]; name += SLOT_NAME) {
        Slot *slot = &s_Slots[s_SlotCount];
        memset(slot, 0, sizeof(*slot));
        snprintf(slot->name, sizeof(slot->name), "%.*s", SLOT_NAME - 1, name);
        slot->isUsed = SaveFile_ReadInfo(s_Save->gameName, slot->name, &slot->info);
        if (!slot->isUsed && !s_Save->dataBuf && SaveFile_IsPspFolder(s_Save->gameName, slot->name)) {
            slot->isUsed = 1;
            snprintf(slot->info.title, sizeof(slot->info.title), "%s", s_Save->title);
        }
        if (!slot->isUsed && s_Save->mode != SAVE_DATA_LIST_SAVE)
            continue;
        if (slot->isUsed && (latest < 0 || CompareDates(&slot->info.date, &s_Slots[latest].info.date) > 0))
            latest = s_SlotCount;
        s_SlotCount++;
    }
    if (latest >= 0)
        s_Chosen = latest;
    if (s_Chosen >= ROWS)
        s_Top = s_Chosen - ROWS + 1;
}

int sceUtilitySavedataInitStart(SaveDataParams *params)
{
    Open();
    s_Save = params;
    FindSlots();
    s_Step = STEP_LIST;
    if (!s_SlotCount)
        Tell(TEXT_NO_DATA, RESULT_NO_DATA);
    return 0;
}

int sceUtilitySavedataUpdate(int speed)
{
    unsigned int pressed;
    (void)speed;
    if (s_Status != UTILITY_RUNNING || !s_Save)
        return 0;
    pressed = ReadPresses();
    if (s_Step == STEP_LIST) {
        UpdateList(pressed);
    } else {
        const int button = UpdateMessage(pressed, 1);
        if (button && s_Step == STEP_TELL)
            CloseSave(s_ResultAfter);
        else if (button == BUTTON_YES)
            RunSave();
        else if (button)
            s_Step = STEP_LIST;
    }
    Overlay_Begin();
    Overlay_Fill(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, COLOR_SHADE);
    DrawList();
    if (s_Step != STEP_LIST)
        DrawMessage();
    DrawKeys(s_Step == STEP_LIST ? TEXT_KEYS_LIST : s_Step == STEP_ASK ? TEXT_KEYS_ASK : TEXT_KEYS_TELL);
    Overlay_End();
    return 0;
}

int sceUtilitySavedataGetStatus(void)
{
    return GetStatus();
}

int sceUtilitySavedataShutdownStart(void)
{
    return ShutDown();
}

int sceUtilityMsgDialogInitStart(MsgDialogParam *params)
{
    Open();
    s_Dialog = params;
    ShowMessage(params->flags & MSG_DIALOG_YES_NO ? STEP_ASK : STEP_TELL, TEXT_YES);
    if (params->mode == MSG_DIALOG_ERROR)
        snprintf(s_GameMessage, sizeof(s_GameMessage), "%08X", (unsigned int)params->err);
    else
        snprintf(s_GameMessage, sizeof(s_GameMessage), "%s", params->msg);
    s_IsNoChosen = s_HasNo && params->flags & MSG_DIALOG_DEFAULT_NO;
    return 0;
}

static void UpdateBox(int canCancel, int *button)
{
    *button = UpdateMessage(ReadPresses(), canCancel);
    if (*button)
        s_Status = UTILITY_QUIT;
    Overlay_Begin();
    Overlay_Fill(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, COLOR_SHADE);
    DrawMessage();
    DrawKeys(s_HasNo ? TEXT_KEYS_ASK : TEXT_KEYS_TELL);
    Overlay_End();
}

int sceUtilityMsgDialogUpdate(int speed)
{
    (void)speed;
    if (s_Status == UTILITY_RUNNING && s_Dialog)
        UpdateBox(!(s_Dialog->flags & MSG_DIALOG_NO_CANCEL), &s_Dialog->pressedButton);
    return 0;
}

int sceUtilityMsgDialogGetStatus(void)
{
    return GetStatus();
}

int sceUtilityMsgDialogShutdownStart(void)
{
    return ShutDown();
}

// The port has everything on the disk already, so the game's data install only gets an answer.
int sceUtilityGamedataInstallInitStart(SaveDataParams *params)
{
    Open();
    s_InstallResult = &params->result;
    ShowMessage(STEP_TELL, TEXT_NO_INSTALL);
    return 0;
}

int sceUtilityGamedataInstallUpdate(int speed)
{
    int button;
    (void)speed;
    if (s_Status != UTILITY_RUNNING || !s_InstallResult)
        return 0;
    UpdateBox(1, &button);
    if (button)
        *s_InstallResult = RESULT_CANCELLED;
    return 0;
}

int sceUtilityGamedataInstallGetStatus(void)
{
    return GetStatus();
}

int sceUtilityGamedataInstallShutdownStart(void)
{
    return ShutDown();
}
