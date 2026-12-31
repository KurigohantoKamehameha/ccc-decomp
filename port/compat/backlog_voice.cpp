#include "backlog_voice.h"

#include "game/pad.h"
#include "game/pad_buttons.h"
#include "game/sound.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"

#include "../platform/platform.h"
#include "../psp/kernel.h"
#include "menu_pointer.h"

// More than a backlog holds
static const int LINE_COUNT = 256;
static const int MOST_VISIBLE = 16;
static const int NO_VOICE = -1;
// In vertical blanks
static const int LONGEST_WAIT = 30;
static const int FADE_TIME = 4;
static const int VOICE_VOLUME = 127;
static const float TOP = 24.0f;
static const float BOTTOM = 260.0f;
static const unsigned int COLOR_CHOSEN = 0x50E0FF;

struct Line {
    const char *text;
    int voice;
};

struct Row {
    const Line *line;
    float y;
    float height;
};

static Line s_Lines[LINE_COUNT];
static int s_NextLine;
static int s_NewVoice = NO_VOICE;
static int s_NewTime;
static Row s_Rows[MOST_VISIBLE];
static int s_RowCount;
static const Line *s_Chosen;
static int s_Played = NO_VOICE;

void BacklogVoice_NoteVoice(int channel, Addr voice)
{
    if (channel != CHANNEL_VOICE)
        return;
    s_NewVoice = voice;
    s_NewTime = Kernel_GetVblankCount();
}

void BacklogVoice_NoteLine(const char *text)
{
    if (!text)
        return;
    s_Lines[s_NextLine].text = text;
    s_Lines[s_NextLine].voice = Kernel_GetVblankCount() - s_NewTime < LONGEST_WAIT ? s_NewVoice : NO_VOICE;
    s_NextLine = (s_NextLine + 1) % LINE_COUNT;
    s_NewVoice = NO_VOICE;
}

// The newest one counts, because another scene may have had its text at the same place.
static const Line *FindLine(const char *text)
{
    int i;
    for (i = 1; i <= LINE_COUNT; i++) {
        const Line *line = &s_Lines[(s_NextLine + LINE_COUNT - i) % LINE_COUNT];
        if (line->text == text)
            return line->voice == NO_VOICE ? 0 : line;
    }
    return 0;
}

void BacklogVoice_StartLines(void)
{
    s_RowCount = 0;
}

unsigned int BacklogVoice_DrawLine(const char *text, float y, int height, unsigned int color)
{
    const Line *line = FindLine(text);
    if (!line || y < TOP || y + height > BOTTOM || s_RowCount == MOST_VISIBLE)
        return color;
    s_Rows[s_RowCount].line = line;
    s_Rows[s_RowCount].y = y;
    s_Rows[s_RowCount].height = (float)height;
    s_RowCount++;
    return line == s_Chosen ? (color & 0xFF000000) | COLOR_CHOSEN : color;
}

static int FindChosenRow(void)
{
    int i;
    for (i = 0; i < s_RowCount; i++) {
        if (s_Rows[i].line == s_Chosen)
            return i;
    }
    return 0;
}

static int FindPointedRow(void)
{
    PlatformPointer pointer;
    int i;
    Platform_GetPointer(&pointer);
    for (i = 0; i < s_RowCount && pointer.isPressed; i++) {
        if (pointer.y >= s_Rows[i].y && pointer.y < s_Rows[i].y + s_Rows[i].height)
            return i;
    }
    return -1;
}

static bool IsPressed(int button)
{
    return g_Pad.btn[button].pressed == PAD_PRESSED;
}

void BacklogVoice_Update(void)
{
    int row = FindChosenRow();
    int i;
    if (!s_RowCount) {
        s_Chosen = 0;
        return;
    }
    for (i = 0; i < s_RowCount; i++)
        MenuPointer_ReportSpot(240.0f, s_Rows[i].y + s_Rows[i].height / 2, 220.0f, s_Rows[i].height / 2, PAD_CIRCLE, 0);
    // The first row is the newest, at the bottom.
    if (IsPressed(PAD_LEFT) && row + 1 < s_RowCount)
        row++;
    if (IsPressed(PAD_RIGHT) && row > 0)
        row--;
    if (IsPressed(PAD_CIRCLE)) {
        const int pointed = FindPointedRow();
        if (pointed >= 0)
            row = pointed;
        s_Played = s_Rows[row].line->voice;
        Sound_PlayVoice(g_Sound, s_Played, CHANNEL_VOICE, 0, 0, VOICE_VOLUME);
        s_NewVoice = NO_VOICE;
    }
    s_Chosen = s_Rows[row].line;
}

void BacklogVoice_Stop(void)
{
    if (s_Played != NO_VOICE)
        Sound_StopVoiceById((int)g_Sound, s_Played, FADE_TIME);
    s_Played = NO_VOICE;
    s_Chosen = 0;
}
