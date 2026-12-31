#include "button_names.h"

#include "../language.h"
#include "../psp/button_label.h"

#include <ctype.h>
#include <string.h>

static const int MAX_NAMED_TEXT = 2048;
static const int MAX_NAME = 48;
static const char COLOR_END[] = "#CDEF";
static const size_t COLOR_END_SIZE = sizeof(COLOR_END) - 1;

// The texts have the code of the game's font, which is Shift JIS.
static const char BUTTON[] = "\x83\x7B\x83\x5E\x83\x93";
static const char KEY[] = "\x83\x4C\x81\x5B";
static const char LEFT_CLICK[] = "\x8D\xB6\x83\x4E\x83\x8A\x83\x62\x83\x4E";
static const char RIGHT_CLICK[] = "\x89\x45\x83\x4E\x83\x8A\x83\x62\x83\x4E";

struct ButtonWord {
    const char *word;
    uint32_t button, english;
};

// In English × and ○ have changed places.
static const ButtonWord s_Words[] = {
    {"\x81\x9B", 0x2000, 0x4000},
    {"\x81\x7E", 0x4000, 0x2000},
    {"\x81\xA0", 0x8000, 0x8000},
    {"\x81\xA2", 0x1000, 0x1000},
    {"\x82\x72\x82\x73\x82\x60\x82\x71\x82\x73", 0x0008, 0x0008},
    {"\x82\x72\x82\x64\x82\x6B\x82\x64\x82\x62\x82\x73", 0x0001, 0x0001},
    {"\x82\x6B", 0x0100, 0x0100},
    {"\x82\x71", 0x0200, 0x0200},
    {"START", 0x0008, 0x0008},
    {"SELECT", 0x0001, 0x0001},
    {"select", 0x0001, 0x0001},
    {"L", 0x0100, 0x0100},
    {"R", 0x0200, 0x0200},
};

static bool IsWide(char c)
{
    const unsigned char byte = (unsigned char)c;
    return (byte >= 0x81 && byte <= 0x9F) || byte >= 0xE0;
}

// Names are ASCII or one of the four signs.
static void WriteName(char *to, const char *name)
{
    static const char *const signs[][2] = {{"○", "\x81\x9B"}, {"×", "\x81\x7E"}, {"□", "\x81\xA0"}, {"△", "\x81\xA2"}};
    for (size_t i = 0; i < sizeof(signs) / sizeof(signs[0]); i++) {
        if (!strcmp(name, signs[i][0])) {
            strcpy(to, signs[i][1]);
            return;
        }
    }
    for (; *name; name++) {
        const char c = *name;
        if (Language_Get() == LANGUAGE_ENGLISH || !isalnum((unsigned char)c)) {
            *to++ = c;
            continue;
        }
        *to++ = '\x82';
        *to++ = (char)(isdigit((unsigned char)c) ? 0x4F + c - '0' : isupper((unsigned char)c) ? 0x60 + c - 'A' : 0x81 + c - 'a');
    }
    *to = 0;
}

// Writes what stands for "□ button", with the space or the end of a line between the two words.
static void WritePhrase(char *to, uint32_t button, const char *between, size_t betweenSize)
{
    const bool isEnglish = Language_Get() == LANGUAGE_ENGLISH;
    int isGamepad;
    const char *name = ButtonLabel_Get(button, &isGamepad);
    const bool isLeft = !strcmp(name, "Left Click");
    if (isLeft || !strcmp(name, "Right Click")) {
        strcpy(to, isEnglish ? (isLeft ? "left click" : "right click") : isLeft ? LEFT_CLICK : RIGHT_CLICK);
        // What ends a colour still has to.
        if (betweenSize == COLOR_END_SIZE)
            strcat(to, COLOR_END);
        return;
    }
    name = !strcmp(name, "Return") ? "Enter" : !strcmp(name, "Escape") ? "Esc" : name;
    WriteName(to, name);
    strncat(to, between, betweenSize);
    strcat(to, isEnglish ? (isGamepad ? "button" : "key") : isGamepad ? BUTTON : KEY);
}

// The button whose name starts here, with the size of the whole phrase, or 0
static const ButtonWord *FindPhrase(const char *text, char before, const char **between, size_t *betweenSize, size_t *size)
{
    const bool isEnglish = Language_Get() == LANGUAGE_ENGLISH;
    const char *const noun = isEnglish ? "button" : BUTTON;
    for (size_t i = 0; i < sizeof(s_Words) / sizeof(s_Words[0]); i++) {
        const ButtonWord &word = s_Words[i];
        const size_t length = strlen(word.word);
        if (strncmp(text, word.word, length) || (!IsWide(*text) && isalpha((unsigned char)before)))
            continue;
        *between = text + length;
        *betweenSize = isEnglish ? **between == ' ' || **between == '\n' : 0;
        if (!strncmp(*between, COLOR_END, COLOR_END_SIZE))
            *betweenSize = COLOR_END_SIZE;
        if (strncmp(*between + *betweenSize, noun, strlen(noun)))
            continue;
        *size = length + *betweenSize + strlen(noun);
        return &word;
    }
    return 0;
}

const char *ButtonNames_Follow(const char *const original)
{
    const char *text = original;
    static char named[MAX_NAMED_TEXT];
    const bool isEnglish = Language_Get() == LANGUAGE_ENGLISH;
    char *to = named;
    char before = 0;
    bool isChanged = false;
    if (!strstr(text, isEnglish ? "button" : BUTTON))
        return text;
    while (*text) {
        const char *between;
        size_t betweenSize, size;
        const ButtonWord *word = FindPhrase(text, before, &between, &betweenSize, &size);
        char phrase[2 * MAX_NAME + 32];
        if (word) {
            WritePhrase(phrase, isEnglish ? word->english : word->button, between, betweenSize);
            isChanged = true;
        } else {
            size = IsWide(*text) && text[1] ? 2 : 1;
            memcpy(phrase, text, size);
            phrase[size] = 0;
        }
        if (to + strlen(phrase) >= named + sizeof(named))
            return original;
        strcpy(to, phrase);
        to += strlen(phrase);
        before = IsWide(*text) ? 0 : text[size - 1];
        text += size;
    }
    return isChanged ? named : original;
}
