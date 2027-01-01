#include "update_notice.h"

#include "../platform/platform.h"
#include "../settings.h"
#include "../version.h"
#include "notice.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A file with nothing but the number, so that nothing else has to be loaded.
#define ADDRESS "https://raw.githubusercontent.com/KurigohantoKamehameha/ccc-decomp/main/port/newest.txt"
#define DOWNLOADS "https://github.com/KurigohantoKamehameha/ccc-decomp/releases"
#define STACK 0x80000
#define MOST_NUMBER 16
#define PARTS 3

typedef enum State { STATE_NOTHING, STATE_ASKING, STATE_NEWER, STATE_SAME, STATE_FAILED } State;

// Written by the thread that asks, before the state
static char s_Newest[MOST_NUMBER];
static int s_State;
static int s_WantsAnswer;
static int s_WantsPage;
static int s_WasSeen;

// Returns 0 for anything but a number such as 0.1.2.
static int ReadVersion(const char *text, int parts[PARTS])
{
    int end = 0;
    if (sscanf(text, "%3d.%3d.%3d%n", &parts[0], &parts[1], &parts[2], &end) != PARTS)
        return 0;
    return text[end] == 0 && strspn(text, "0123456789.") == (size_t)end;
}

static State Compare(const char *newest)
{
    int now[PARTS], other[PARTS];
    int i;
    if (!ReadVersion(PORT_VERSION, now) || !ReadVersion(newest, other))
        return STATE_FAILED;
    for (i = 0; i < PARTS; i++) {
        if (now[i] != other[i])
            return other[i] > now[i] ? STATE_NEWER : STATE_SAME;
    }
    return STATE_SAME;
}

static void Ask(void *argument)
{
    (void)argument;
    const int size = Platform_LoadWebText(ADDRESS, s_Newest, sizeof(s_Newest));
    if (size > 0)
        s_Newest[strcspn(s_Newest, "\r\n")] = 0;
    __atomic_store_n(&s_State, size > 0 ? Compare(s_Newest) : STATE_FAILED, __ATOMIC_RELEASE);
}

static State GetState(void)
{
    return (State)__atomic_load_n(&s_State, __ATOMIC_ACQUIRE);
}

static void Start(void)
{
    if (GetState() == STATE_ASKING)
        return;
    s_State = STATE_ASKING;
    if (!Platform_StartThread(Ask, 0, STACK))
        s_State = STATE_FAILED;
}

void UpdateNotice_Start(void)
{
    if (Settings_Get(SETTING_TELLS_UPDATES))
        Start();
}

void UpdateNotice_Ask(void)
{
    s_WantsAnswer = 1;
    UpdateNotice_Start();
}

void UpdateNotice_Check(void)
{
    static const char *const asking[LANGUAGE_COUNT] = {"確認しています…", "Checking...", "正在检查…"};
    s_WantsAnswer = 1;
    s_WantsPage = 1;
    Notice_Show(asking);
    Start();
}

static void Show(void)
{
    static char texts[LANGUAGE_COUNT][80];
    static const char *const shown[LANGUAGE_COUNT] = {texts[0], texts[1], texts[2]};
    snprintf(texts[LANGUAGE_JAPANESE], sizeof(texts[0]), "新しいバージョン %s が公開されています", s_Newest);
    snprintf(texts[LANGUAGE_ENGLISH], sizeof(texts[0]), "Version %s is out", s_Newest);
    snprintf(texts[LANGUAGE_CHINESE], sizeof(texts[0]), "新版本 %s 已发布", s_Newest);
    Notice_Show(shown);
}

// Whether a button or the mouse went down since the last call
static int IsAnythingPressed(void)
{
    static int wasPressed = 1;
    PlatformPad pad;
    PlatformPointer pointer;
    int isPressed, isNew;
    Platform_ReadPad(&pad);
    Platform_GetPointer(&pointer);
    isPressed = pad.buttons || pointer.isPressed;
    isNew = isPressed && !wasPressed;
    wasPressed = isPressed;
    return isNew;
}

void UpdateNotice_ShowOnTitle(void)
{
    const int isPressed = IsAnythingPressed();
    if (GetState() != STATE_NEWER || s_WasSeen || !Settings_Get(SETTING_TELLS_UPDATES))
        return;
    Show();
    if (isPressed) {
        s_WasSeen = 1;
        Notice_Show(0);
    }
}

void UpdateNotice_Answer(void)
{
    static const char *const same[LANGUAGE_COUNT] = {"最新のバージョンです", "This is the newest version", "已是最新版本"};
    static const char *const failed[LANGUAGE_COUNT] = {"確認できませんでした", "No answer now", "无法确认"};
    const State state = GetState();
    const int wantsPage = s_WantsPage;
    if (!s_WantsAnswer || state == STATE_ASKING || state == STATE_NOTHING)
        return;
    s_WantsAnswer = s_WantsPage = 0;
    if (!wantsPage && !Settings_Get(SETTING_TELLS_UPDATES))
        return;
    if (state == STATE_NEWER) {
        Show();
        if (wantsPage)
            Platform_OpenWebPage(DOWNLOADS);
    } else {
        Notice_Show(state == STATE_SAME ? same : failed);
    }
}
