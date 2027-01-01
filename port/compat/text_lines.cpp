#include "text_lines.h"

#include "english.h"
#include "game_text.h"

#include "game/render_task.h"
#include "game/text_funcs.h"
#include "game/text_scroll.h"

extern "C" {
#include "../psp/hardware.h"
}

#include <ctype.h>
#include <string.h>

// In points. Narration begins at the left edge, a dialogue next to the portrait.
static const float NARRATION_END = 60.0f;
static const int NARRATION_WIDTH = 450;
static const int DIALOGUE_WIDTH = 312;
static const int LETTER_WIDTH = 7;
static const int KANJI_WIDTH = 14;
static const int ENGLISH_WRAP = 80;
static const int MAX_TEXT = 1024;
static const int COLOR_SIZE = 11;
static const int END_SIZE = 5;

static bool IsWide(const char *text)
{
    const unsigned char byte = (unsigned char)*text;
    return ((byte >= 0x81 && byte <= 0x9F) || (byte >= 0xE0 && byte <= 0xFC)) && text[1];
}

// A letter, or a mark that is not shown
static int GetSize(const char *text)
{
    int size = IsWide(text) ? 2 : 1;
    if (*text == '#' && text[1] == 'C')
        size = !strncmp(text, "#CDEF", END_SIZE) ? END_SIZE : COLOR_SIZE;
    return size < (int)strlen(text) ? size : (int)strlen(text);
}

static const char *SkipMarks(const char *text)
{
    while (*text == '#')
        text += GetSize(text);
    return text;
}

static bool IsOneOf(const char *letter, const char *list)
{
    for (; *list; list += IsWide(list) ? 2 : 1) {
        if (*letter == *list && (!IsWide(list) || letter[1] == list[1]))
            return true;
    }
    return false;
}

// In Shift JIS: what a Japanese line ends with when the next one is not its continuation, and what begins something new. Chinese has the same
// marks, and other quotation marks.
static const char JAPANESE_ENDS[] = "\x81\x42\x81\x48\x81\x49\x81\x63\x81\x5C\x81\x5B\x81\x76\x81\x78\x81\x6A\x81\x68.!?";
static const char JAPANESE_STARTS[] = "\x81\x75\x81\x77\x81\x69\x81\x67\x81\x40\x81\x63\x81\x5C\x81\x45 ";
static const char ENGLISH_ENDS[] = ".!?:;\x81\x63\x81\x5C\x81\x5B";

static bool IsChineseDash(const char *letter)
{
    static char dash[4];
    if (Language_Get() != LANGUAGE_CHINESE)
        return false;
    // Its code comes from the font of the translation.
    if (!dash[0])
        GameText_Convert("—", dash, sizeof(dash));
    return IsOneOf(letter, dash);
}

static bool GoesOn(const char *last, const char *next)
{
    next = SkipMarks(next);
    if (!last || !*next)
        return false;
    if (Language_Get() != LANGUAGE_ENGLISH)
        return !IsOneOf(last, JAPANESE_ENDS) && !IsOneOf(next, JAPANESE_STARTS) && IsWide(next) && !IsChineseDash(last) &&
               !IsChineseDash(next);
    if (IsWide(next) || IsOneOf(last, ENGLISH_ENDS))
        return false;
    return islower((unsigned char)*next) || (*next == 'I' && (next[1] == ' ' || next[1] == '\''));
}

static int Measure(const char *start, const char *end, const TextScroll *scroll)
{
    char line[MAX_TEXT];
    int width = 0;
    memcpy(line, start, end - start);
    line[end - start] = 0;
    Text_Parse(line, scroll->width, scroll->height, -1, -1, &width, 0, 0, 0, 0, BY_LANGUAGE(10, ENGLISH_LETTER));
    return width;
}

// A sentence from start to end whose lines have become one. Breaks it again where it gets too long and returns the number of its lines.
static int BreakLines(char *start, char *end, int room, const TextScroll *scroll)
{
    char *line = start, *space = 0;
    int count = 1;
    for (char *at = start; at <= end; at += at < end ? GetSize(at) : 1) {
        if (at < end && *at != ' ')
            continue;
        if (space && Measure(line, at, scroll) > room) {
            *space = '\n';
            line = space + 1;
            count++;
        }
        space = at;
    }
    return count;
}

// English words get a space between them, and the sentence is broken anew.
static void JoinEnglish(char *text, int room, const TextScroll *scroll)
{
    char *start = text, *last = 0;
    int count = 1;
    for (char *at = text;;) {
        if (*at && *at != '\n') {
            last = *at == '#' ? last : at;
            at += GetSize(at);
            continue;
        }
        if (*at && GoesOn(last, at + 1)) {
            count++;
            at++;
            continue;
        }
        if (count > 1) {
            char before[MAX_TEXT];
            memcpy(before, start, at - start);
            for (char *next = start; next < at; next++)
                *next = *next == '\n' ? ' ' : *next;
            if (BreakLines(start, at, room, scroll) >= count)
                memcpy(start, before, at - start);
        }
        if (!*at)
            return;
        start = ++at;
        last = 0;
        count = 1;
    }
}

// Japanese has no spaces, so only whole lines come together.
static void JoinJapanese(char *text, int room, const TextScroll *scroll)
{
    char *start = text, *last = 0;
    for (char *at = text; *at;) {
        if (*at != '\n') {
            last = *at == '#' ? last : at;
            at += GetSize(at);
            continue;
        }
        if (GoesOn(last, at + 1)) {
            const char *end = strchr(at + 1, '\n');
            const int width = Measure(start, at, scroll) + Measure(at + 1, end ? end : at + strlen(at), scroll);
            if (width <= room) {
                memmove(at, at + 1, strlen(at));
                continue;
            }
        }
        start = ++at;
        last = 0;
    }
}

static int GetMargins(void)
{
    int x, y;
    Hardware_GetMargins(&x, &y);
    return 2 * x;
}

int TextLines_GetWrap(int wrap)
{
    const int margins = GetMargins();
    if (wrap <= 0 || !margins)
        return wrap;
    // The scripts count with the Japanese limit, which would leave a gap below a long English line.
    if (Language_Get() == LANGUAGE_ENGLISH)
        return (wrap < ENGLISH_WRAP ? ENGLISH_WRAP : wrap) + margins / LETTER_WIDTH;
    return wrap + margins / KANJI_WIDTH;
}

const char *TextLines_Get(const RenderTask *task)
{
    static char joined[MAX_TEXT];
    const char *text = English_Follow((const char *)task->data);
    const TextScroll *scroll = (const TextScroll *)task->param;
    const int margins = GetMargins();
    const int room = (task->position[0].base < NARRATION_END ? NARRATION_WIDTH : DIALOGUE_WIDTH) + margins;
    // Small letters above words and texts for one servant are measured by the game itself.
    if (!text || !scroll || !margins || !strchr(text, '\n') || strlen(text) >= sizeof(joined) || strstr(text, "#R") || strstr(text, "#S"))
        return text;
    strcpy(joined, text);
    if (Language_Get() == LANGUAGE_ENGLISH)
        JoinEnglish(joined, room, scroll);
    else
        JoinJapanese(joined, room, scroll);
    return joined;
}
