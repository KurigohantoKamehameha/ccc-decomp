#include "report.h"

#include "../language.h"
#include "../platform/platform.h"
#include "../settings.h"
#include "../version.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "problem-report.txt"
// The end of a log says more than its beginning.
#define MOST_LOG 0x20000
#define NEW_PAGE PORT_WEB_PAGE "/issues/new?body="

static void Write(PlatformFile *file, const char *text, int *isFine)
{
    const int length = (int)strlen(text);
    *isFine &= Platform_Write(file, text, length) == length;
}

static int IsSeparator(char letter)
{
    return letter == '/' || letter == '\\';
}

// A path from the root on, as it stands in a line: C:\ or C:/ or /, but not the // of an address
static int IsPathStart(const char *line, const char *at)
{
    const int isFirst = at == line || !isalnum((unsigned char)at[-1]);
    if (isFirst && isalpha((unsigned char)at[0]) && at[1] == ':' && IsSeparator(at[2]))
        return 1;
    if (at[0] == '\\' && at[1] == '\\')
        return 1;
    return at[0] == '/' && isFirst && (at == line || (at[-1] != '/' && at[-1] != ':')) && at[1] != '/' && at[1] != ' ' && at[1];
}

static int IsHomeParent(const char *name, int length)
{
    return (length == 5 && !memcmp(name, "Users", 5)) || (length == 4 && !memcmp(name, "home", 4));
}

// Folders often have the name of the player in them, so only the last part of a path stays.
static void HidePath(char *line)
{
    char *start, *last, *before, *at;
    for (start = line; *start && !IsPathStart(line, start); start++)
        ;
    if (!*start)
        return;
    for (last = at = start; *at; at++) {
        if (IsSeparator(*at) && at[1])
            last = at;
    }
    for (before = last; before > start && !IsSeparator(before[-1]); before--)
        ;
    if (IsHomeParent(before, (int)(last - before)))
        snprintf(start, 4, "...");
    else
        memmove(start, last + 1, strlen(last + 1) + 1);
}

static void WriteLog(PlatformFile *file, const char *name, const char *title, int *isFine)
{
    PlatformFile *log = Platform_Open(PLATFORM_FOLDER_SAVE, name, 0);
    char *text, *line, *end;
    int64_t size, start;
    int length;
    if (!log)
        return;
    size = Platform_GetSize(log);
    start = size > MOST_LOG ? size - MOST_LOG : 0;
    text = malloc(MOST_LOG + 1);
    length = text ? Platform_ReadAt(log, start, text, MOST_LOG) : 0;
    Platform_Close(log);
    if (length > 0) {
        text[length] = 0;
        Write(file, title, isFine);
        for (line = text; line && *line; line = end) {
            end = strchr(line, '\n');
            if (end)
                *end++ = 0;
            line[strcspn(line, "\r")] = 0;
            HidePath(line);
            Write(file, line, isFine);
            Write(file, "\r\n", isFine);
        }
    }
    free(text);
}

static int WriteFile(void)
{
    PlatformFile *file = Platform_Open(PLATFORM_FOLDER_SAVE, FILE_NAME, 1);
    static const char *const languages[LANGUAGE_COUNT] = {"Japanese", "English", "Chinese"};
    char line[256], name[128];
    int isFine = 1;
    int i;
    if (!file)
        return 0;
    Platform_GetSystemName(name, sizeof(name));
    snprintf(line, sizeof(line), "Fate/Extra CCC port %s, %d-bit\r\nSystem: %s\r\nLanguage: %s\r\n\r\nChanged settings\r\n", PORT_VERSION,
        (int)sizeof(void *) * 8, name, languages[Language_Get()]);
    Write(file, line, &isFine);
    for (i = 0; i < SETTING_COUNT; i++) {
        if (Settings_Get((SettingId)i) == Settings_GetDefault((SettingId)i))
            continue;
        snprintf(line, sizeof(line), "%s=%d\r\n", Settings_GetName((SettingId)i), Settings_Get((SettingId)i));
        Write(file, line, &isFine);
    }
    WriteLog(file, "log.txt", "\r\nThis time\r\n", &isFine);
    WriteLog(file, "log-before.txt", "\r\nThe time before\r\n", &isFine);
    return Platform_Close(file) && isFine;
}

static void AddToAddress(char *address, size_t size, const char *text)
{
    size_t length = strlen(address);
    for (; *text && length + 4 < size; text++)
        length += (size_t)snprintf(address + length, size - length, isalnum((unsigned char)*text) ? "%c" : "%%%02X", (unsigned char)*text);
}

int Report_Make(void)
{
    static const char *const questions[LANGUAGE_COUNT] = {
        "何が起きましたか？\n\n\nその前に何をしていましたか？\n\n\nここに " FILE_NAME " をドロップしてください（「save」フォルダーにあります）。\n",
        "What happened?\n\n\nWhat did you do before?\n\n\nPlease drop " FILE_NAME " here (it is in the folder \"save\").\n",
        "发生了什么？\n\n\n在那之前做了什么？\n\n\n请把 " FILE_NAME " 拖到这里（在“save”文件夹中）。\n",
    };
    char address[2048] = NEW_PAGE;
    if (!WriteFile())
        return 0;
    AddToAddress(address, sizeof(address), questions[Language_Get()]);
    Platform_ShowFolder(PLATFORM_FOLDER_SAVE);
    Platform_OpenWebPage(address);
    return 1;
}
