#include "subtitles.h"

#include "english.h"

#include "game/text_funcs.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

// The list in the English patch: which sound, where and when it is shown, and its lines
#define LIST_ADDRESS 0x08FE46C8u
#define LIST_COUNT 1365
#define ENTRY_SIZE 12
#define LINE_SIZE 8
#define NO_CHANNEL -1

#define MOST_SHOWN 3
#define MOST_ROWS 30
#define ROW_HEIGHT 18
#define LETTER_SIZE 15
#define WRAP 80
#define IMAGE 0x200000
#define PRIORITY 13
#define ALIGN_SHADOW 0x42
#define ALIGN_TEXT 0x82
#define COLOR_TEXT 0xFFFFFFu
#define COLOR_SHADOW 0u

enum When { WHEN_NO_SCENE, WHEN_BATTLE };

enum Place { PLACE_BOTTOM, PLACE_TOP, PLACE_PROFILE, PLACE_SECOND_TOP, PLACE_COUNT };

struct PlaceRule {
    int y;
    bool growsUp;
    int count;
    int layer;
};

// The patch has the third one at 282, where the picture ends before the letters do.
static const PlaceRule s_Rules[PLACE_COUNT] = {{280, true, 3, 1}, {45, false, 3, 1}, {278, true, 1, 4}, {50, false, 1, 1}};

struct Shown {
    const unsigned char *lines;
    int lineCount;
    int line;
    int steps;
    int channel;
    int firstRow, rowCount;
    unsigned int sound;
    bool isActive;
};

static Shown s_Shown[PLACE_COUNT][MOST_SHOWN];
static bool s_IsBattle;
static int s_SceneSteps;
static int s_ProfileAlpha;

static unsigned int Read16(const unsigned char *p)
{
    return p[0] | p[1] << 8;
}

static unsigned int Read32(const unsigned char *p)
{
    return Read16(p) | Read16(p + 2) << 16;
}

static unsigned int MakeHash(const char *name)
{
    unsigned int hash = 0;
    for (; *name; name++)
        hash = tolower((unsigned char)*name) + (hash << 6) + (hash << 16) - hash;
    return hash;
}

static const unsigned char *FindEntry(unsigned int sound)
{
    const unsigned char *entry = (const unsigned char *)English_GetText(LIST_ADDRESS);
    if (!*entry)
        return 0;
    for (int i = 0; i < LIST_COUNT; i++, entry += ENTRY_SIZE) {
        if (Read32(entry) == sound)
            return entry;
    }
    return 0;
}

static const unsigned char *GetLine(const Shown *shown)
{
    return shown->lines + shown->line * LINE_SIZE;
}

// The first byte says how many rows the text has.
static const char *GetText(const Shown *shown)
{
    return English_GetText(Read32(GetLine(shown)));
}

static bool IsRowFree(const Shown *shown, int row)
{
    for (int i = 0; i < MOST_SHOWN; i++) {
        if (shown[i].isActive && row >= shown[i].firstRow && row < shown[i].firstRow + shown[i].rowCount)
            return false;
    }
    return true;
}

// The lines nearest to the edge of the picture that are free
static void TakeRows(Shown *all, Shown *shown)
{
    const int count = *GetText(shown);
    int found = 0;
    int row = 0;
    shown->rowCount = 0;
    for (; row < MOST_ROWS && found < count; row++)
        found = IsRowFree(all, row) ? found + 1 : 0;
    shown->firstRow = found == count ? row - count : 0;
    shown->rowCount = count;
}

static int CountRest(const Shown *shown)
{
    int steps = shown->steps;
    for (int i = shown->line + 1; i < shown->lineCount; i++)
        steps += Read16(shown->lines + i * LINE_SIZE + 6);
    return steps;
}

static void StartLine(Shown *all, Shown *shown)
{
    shown->steps = Read16(GetLine(shown) + 6);
    if (GetText(shown)[0])
        TakeRows(all, shown);
}

static void Show(unsigned int sound, int channel)
{
    // A new voice on the same channel ends the one before.
    for (int i = 0; i < PLACE_COUNT && channel != NO_CHANNEL; i++) {
        for (int k = 0; k < s_Rules[i].count; k++) {
            if (s_Shown[i][k].isActive && s_Shown[i][k].channel == channel)
                s_Shown[i][k].isActive = false;
        }
    }
    const unsigned char *entry = FindEntry(sound);
    if (!entry)
        return;
    const int place = entry[5];
    const int when = entry[6];
    if (place >= PLACE_COUNT || (when == WHEN_BATTLE && !s_IsBattle) || (place == PLACE_TOP && when == WHEN_NO_SCENE && s_SceneSteps))
        return;
    Shown *all = s_Shown[place];
    Shown *chosen = 0;
    for (int k = 0; k < s_Rules[place].count; k++) {
        if (all[k].isActive && all[k].sound == sound && !all[k].line) {
            all[k].steps = Read16(GetLine(&all[k]) + 6);
            return;
        }
        if (!all[k].isActive && (!chosen || chosen->isActive))
            chosen = &all[k];
        else if (!chosen || (chosen->isActive && CountRest(&all[k]) < CountRest(chosen)))
            chosen = &all[k];
    }
    chosen->sound = sound;
    chosen->channel = channel;
    chosen->lineCount = entry[7];
    chosen->lines = (const unsigned char *)English_GetText(Read32(entry + 8));
    chosen->line = 0;
    chosen->isActive = true;
    StartLine(all, chosen);
}

void Subtitles_ShowVoice(int channel, const char *name)
{
    if (Language_Get() == LANGUAGE_ENGLISH && name)
        Show(MakeHash(name), channel);
}

void Subtitles_ShowSe(int bank, int tone)
{
    char name[32];
    if (Language_Get() != LANGUAGE_ENGLISH)
        return;
    sprintf(name, "%d.%d", bank, tone);
    Show(MakeHash(name), NO_CHANNEL);
}

void Subtitles_SetBattle(int isBattle)
{
    s_IsBattle = isBattle != 0;
}

void Subtitles_NoteScene(void)
{
    static const int STEPS = 8;
    s_SceneSteps = STEPS;
}

void Subtitles_SetProfileAlpha(int alpha)
{
    s_ProfileAlpha = alpha;
}

// These two are sung over and over.
static bool IsRepeated(unsigned int sound)
{
    static unsigned int first, second;
    if (!first) {
        first = MakeHash("sound/bgm/bgm_bb_voice_02.at3");
        second = MakeHash("sound/bgm/bgm_bb_voice_03.at3");
    }
    return sound == first || sound == second;
}

static void DrawText(const Shown *shown, const PlaceRule &rule, int alpha)
{
    const char *text = GetText(shown) + 1;
    const float x = (float)(short)Read16(GetLine(shown) + 4);
    const int rows = rule.growsUp ? -shown->firstRow - shown->rowCount : shown->firstRow;
    const float y = (float)(rule.y + rows * ROW_HEIGHT);
    static const float shadows[][2] = {{1, 1}, {0, 1}, {1, 0}};
    for (int i = 0; i < 3; i++)
        Text_DrawFormatted(x + shadows[i][0], y + shadows[i][1], 1.0f, 1.0f, LETTER_SIZE, LETTER_SIZE, 0, 0, 0, WRAP, text, ALIGN_SHADOW,
            COLOR_SHADOW | alpha << 24, 0, IMAGE, rule.layer, PRIORITY, 0, 0);
    Text_DrawFormatted(x, y, 1.0f, 1.0f, LETTER_SIZE, LETTER_SIZE, 0, 0, 0, WRAP, text, ALIGN_TEXT, COLOR_TEXT | alpha << 24, 0, IMAGE,
        rule.layer, PRIORITY, 0, 0);
}

// Goes on to the next line when it is time. Returns false after the last one.
static bool Step(Shown *all, Shown *shown)
{
    if (--shown->steps > 0)
        return true;
    if (++shown->line == shown->lineCount) {
        if (!IsRepeated(shown->sound))
            return false;
        shown->line = 0;
    }
    StartLine(all, shown);
    return true;
}

void Subtitles_Draw(void)
{
    if (Language_Get() != LANGUAGE_ENGLISH)
        return;
    if (s_SceneSteps)
        s_SceneSteps--;
    for (int i = 0; i < PLACE_COUNT; i++) {
        for (int k = 0; k < s_Rules[i].count; k++) {
            Shown *shown = &s_Shown[i][k];
            if (!shown->isActive)
                continue;
            shown->isActive = Step(s_Shown[i], shown);
            if (shown->isActive)
                DrawText(shown, s_Rules[i], i == PLACE_PROFILE ? s_ProfileAlpha : 0xFF);
        }
    }
    s_ProfileAlpha = 0;
}
