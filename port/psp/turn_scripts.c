// Scripts are words with texts between them, and nothing says where one starts. Most follow a known
// command, the others are found by their look: letters, then zeros until the next word.
#include "turn_kinds.h"

#ifdef TURNS_FILES

#include <stdlib.h>
#include <string.h>

enum {
    PLAY_VOICE = 0x2311,
    SET_POINT_NAMES = 0x0E16,
    // Its name can be a single digit.
    SET_PART_NAME = 0x0F28
};

// A command, and how many words after it its text comes
typedef struct TextPlace {
    uint8_t group, command, distance;
} TextPlace;

static const TextPlace s_Places[] = {
    {0x00, 0x32, 1},
    {0x13, 0x0F, 3},
    {0x13, 0x0F, 4},
    {0x13, 0x0F, 5},
    {0x13, 0x10, 1},
    {0x13, 0x13, 5},
    {0x13, 0x14, 3},
    {0x13, 0x15, 5},
    {0x13, 0x16, 5},
    {0x13, 0x17, 5},
    {0x13, 0x18, 1},
    {0x13, 0x19, 3},
    {0x13, 0x1A, 1},
    {0x13, 0x1B, 1},
    {0x13, 0x1C, 5},
    {0x13, 0x21, 3},
    {0x13, 0x22, 3},
    {0x13, 0x23, 3},
    {0x13, 0x24, 3},
    {0x13, 0x25, 3},
    {0x13, 0x26, 3},
    {0x13, 0x27, 1},
    {0x13, 0x29, 1},
    {0x13, 0x2B, 1},
    {0x13, 0x2D, 1},
    {0x13, 0x2E, 1},
    {0x13, 0x2F, 3},
    {0x13, 0x31, 5},
    {0x13, 0x36, 1},
    {0x13, 0x37, 3},
    {0x13, 0x38, 1},
    {0x13, 0x39, 1},
    {0x13, 0x3A, 1},
    {0x13, 0x3E, 1},
    {0x13, 0x3F, 1},
    {0x13, 0x42, 1},
    {0x13, 0x43, 1},
    {0x13, 0x44, 5},
    {0x13, 0x45, 5},
    {0x13, 0x47, 3},
    {0x13, 0x48, 3},
    {0x13, 0x4A, 5},
    {0x13, 0x4E, 3},
    {0x13, 0x51, 1},
    {0x13, 0x52, 3},
    {0x13, 0x53, 3},
    {0x13, 0x58, 1},
    {0x13, 0x59, 3},
    {0x13, 0x5A, 5},
    {0x13, 0x5B, 3},
    {0x13, 0x5D, 5},
    {0x13, 0x62, 5},
    {0x13, 0x63, 5},
    {0x13, 0x67, 1},
    {0x13, 0x70, 11},
    {0x13, 0x72, 2},
    {0x13, 0x73, 1},
    {0x13, 0x75, 3},
    {0x13, 0x76, 1},
    {0x13, 0x77, 1},
    {0x13, 0x7A, 3},
    {0x13, 0x7B, 5},
    {0x13, 0x7F, 5},
    {0x13, 0x81, 1},
    {0x13, 0x85, 1},
    {0x13, 0x93, 1},
    {0x13, 0x94, 2},
    {0x13, 0x95, 1},
    {0x13, 0x99, 1},
    {0x13, 0x9C, 1},
    {0x13, 0x9D, 2},
    {0x13, 0xA1, 1},
    {0x13, 0xA3, 1},
    {0x13, 0xA6, 1},
    {0x13, 0xA7, 1},
    {0x13, 0xA8, 1},
    {0x13, 0xA9, 2},
    {0x13, 0xAA, 1},
    {0x13, 0xB0, 1},
    {0x13, 0xB6, 3},
    {0x13, 0xB7, 1},
    {0x0F, 0x05, 3},
    {0x0F, 0x07, 3},
    {0x0F, 0x0D, 5},
    {0x14, 0x5E, 3},
    {0x15, 0x25, 1},
    {0x15, 0x26, 1},
    {0x15, 0x30, 4},
    {0x15, 0x31, 4},
    {0x16, 0x0F, 5},
    {0x16, 0x1B, 7},
    {0x16, 0x2D, 5},
    {0x16, 0x34, 8},
    {0x16, 0x3C, 3},
    {0x16, 0x3F, 1},
    {0x16, 0x57, 1},
    {0x16, 0x5B, 1},
    {0x19, 0x10, 1},
    {0x19, 0x20, 3},
    {0x19, 0x29, 1},
    {0x1A, 0x02, 11},
    {0x1A, 0x2D, 5},
    {0x1A, 0x3D, 3},
    {0x1A, 0x3F, 3},
    {0x1A, 0x41, 5},
    {0x1A, 0x44, 3},
    {0x1A, 0x45, 1},
    {0x1A, 0x46, 1},
    {0x1A, 0x47, 1},
    {0x1A, 0x48, 1},
    {0x1E, 0x07, 3},
    {0x1E, 0x67, 3},
    {0x1E, 0x6F, 1},
    {0x1F, 0x0C, 1},
    {0x1F, 0x00, 3},
    {0x20, 0x06, 2},
    {0x28, 0x0F, 2},
    {0x32, 0x9A, 5},
    {0x32, 0x9B, 5},
    {0x35, 0x10, 7},
    {0x35, 0x22, 3},
    {0x35, 0x45, 9},
    {0x37, 0x02, 1},
    {0x37, 0x12, 2},
    {0x37, 0x17, 1},
};

typedef struct Script {
    TurnFile *file;
    // For each word, whether another word of the script has its place
    uint8_t *isPointedTo;
} Script;

static int IsFirstOfTwo(uint8_t c)
{
    return (c >= 0x81 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFC);
}

static int IsSecondOfTwo(uint8_t c)
{
    return c >= 0x40 && c <= 0xFC && c != 0x7F;
}

// The length of the text that starts here, or 0. Zeros fill the rest of its last word.
static int MeasureText(const TurnFile *file, int at)
{
    int length = 0;
    int i;
    for (;; length++) {
        uint8_t c;
        if (at + length >= file->size || file->known[at + length] == TURN_NUMBER)
            return 0;
        c = file->data[at + length];
        if (!c)
            break;
        if (IsFirstOfTwo(c)) {
            length++;
            if (at + length >= file->size || !IsSecondOfTwo(file->data[at + length]))
                return 0;
        } else if ((c < 0x20 && c != '\n' && c != '\r' && c != '\t') || c >= 0x7F) {
            return 0;
        }
    }
    for (i = length; i % 4; i++) {
        if (at + i < file->size && file->data[at + i])
            return 0;
    }
    return length;
}

static int TurnText(TurnFile *file, int at, int length)
{
    int end = at + (length / 4 + 1) * 4;
    if (end > file->size)
        end = file->size;
    Turn_Bytes(file, at, end - at);
    return end;
}

static int IsLikelyFloat(uint32_t word)
{
    const int exponent = word >> 24 & 127;
    return exponent >= 0x3C && exponent <= 0x44;
}

static int IsLetterOrDigit(uint8_t c)
{
    return (c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == '_';
}

// Some floats have letters for bytes. What could be both is a text if it starts like one: four
// Japanese letters, or some with kana or punctuation among them, or Latin letters alone.
static int StartsLikeText(const uint8_t *text, int length)
{
    int japanese = 0;
    int kana = 0;
    int latin = 0;
    int i;
    // The signs for a color, a reading or a name
    for (i = 0; i < length - 1 && i < 12; i++) {
        if (length >= 12 && text[i] == '#' && (text[i + 1] == 'C' || text[i + 1] == 'R' || text[i + 1] == 'T'))
            return 1;
    }
    if (length > 8)
        length = 8;
    for (i = 0; i < length; i++) {
        if (IsFirstOfTwo(text[i])) {
            japanese++;
            kana += text[i] <= 0x83;
            i++;
        } else {
            latin += IsLetterOrDigit(text[i]);
        }
    }
    return japanese * 2 >= length || kana >= 2 || latin == length;
}

// Up to three letters are more often a small number or a place in the script.
static int IsShortText(const TurnFile *file, int at, int length)
{
    const uint8_t *text = file->data + at;
    if (length == 1)
        return text[0] == '\n';
    if (length == 2)
        return IsFirstOfTwo(text[0]) || (text[0] >= 'A' && IsLetterOrDigit(text[1]));
    return Turn_Get4(file, at) >= (uint32_t)file->size;
}

static int IsText(const Script *script, int at, int length, int isAfterText)
{
    const TurnFile *file = script->file;
    const uint8_t *text = file->data + at;
    const uint32_t first = Turn_Get4(file, at);
    const int isPointedTo = script->isPointedTo[at / 4];
    if (!length)
        return 0;
    if (length < 4)
        return IsShortText(file, at, length) && (length == 3 || (isAfterText && isPointedTo));
    if (length == 4 && IsFirstOfTwo(text[0]) && text[2] < 0x80)
        return 0;
    // Two numbers that follow each other, perhaps with a text behind them
    if (text[1] < '0' && text[1] == text[3] && text[2] == text[0] + 1)
        return 0;
    if (!IsLikelyFloat(first))
        return 1;
    if (length >= 8)
        return StartsLikeText(text, length) || (isPointedTo && !IsLikelyFloat(Turn_Get4(file, at + 4)));
    return isPointedTo && StartsLikeText(text, length);
}

// Commands that say where a number is: the voice of a line of text
static void TurnVoices(TurnFile *file)
{
    int at;
    for (at = 0; at + 8 <= file->size; at += 4) {
        const uint32_t place = Turn_Get4(file, at + 4);
        if (Turn_Get4(file, at) == PLAY_VOICE && place % 4 == 0 && place + 4 <= (uint32_t)file->size)
            Turn_Words(file, place, 1);
    }
}

// The names of the paths in a map, often of two letters only: their number, then where each one starts
static void TurnPointNames(TurnFile *file)
{
    int at, i;
    for (at = 0; at + 8 <= file->size; at += 4) {
        const uint32_t table = Turn_Get4(file, at + 4);
        uint32_t count;
        if (Turn_Get4(file, at) != SET_POINT_NAMES || table % 4 || table + 4 > (uint32_t)file->size)
            continue;
        count = Turn_Get4(file, table);
        if (count > 0xFF || count > (file->size - table - 4) / 4)
            continue;
        for (i = 1; i <= (int)count; i++) {
            const uint32_t name = Turn_Get4(file, table + i * 4);
            const int length = name % 4 == 0 && name < (uint32_t)file->size ? MeasureText(file, name) : 0;
            if (length)
                TurnText(file, name, length);
        }
    }
}

static void TurnTexts(Script *script)
{
    TurnFile *file = script->file;
    int at, isAfterText;
    size_t i;
    for (at = 0; at + 4 <= file->size; at += 4) {
        const uint32_t word = Turn_Get4(file, at);
        if (file->known[at] || word > 0xFFFF)
            continue;
        for (i = 0; i < sizeof(s_Places) / sizeof(s_Places[0]); i++) {
            const int text = at + s_Places[i].distance * 4;
            if (word == (uint32_t)(s_Places[i].group | s_Places[i].command << 8) && text < file->size) {
                const int length = MeasureText(file, text);
                if (length > 3 || (length && word == SET_PART_NAME) ||
                    (length && s_Places[i].command && IsShortText(file, text, length)))
                    TurnText(file, text, length);
            }
        }
    }
    for (at = 0, isAfterText = 0; at + 4 <= file->size;) {
        const int length = MeasureText(file, at);
        if (length && (file->known[at] || IsText(script, at, length, isAfterText))) {
            at = TurnText(file, at, length);
            isAfterText = 1;
        } else {
            at += 4;
            isAfterText = 0;
        }
    }
}

// The names of the characters: where each one starts, then the texts
static void TurnNames(TurnFile *file)
{
    int at = 0;
    while (at + 4 <= file->size && Turn_Get4(file, at))
        at += 4;
    Turn_Words(file, 0, at / 4);
    Turn_Bytes(file, at, file->size - at);
}

void Turn_Script(TurnFile *file)
{
    Script script = {file, 0};
    int at;
    if (strstr(file->name, "cmn/init.")) {
        Turn_AllWords(file);
        return;
    }
    if (strstr(file->name, "cmn/chr_tbl.")) {
        TurnNames(file);
        return;
    }
    TurnVoices(file);
    TurnPointNames(file);
    script.isPointedTo = calloc(1, file->size / 4 + 1);
    if (script.isPointedTo) {
        for (at = 0; at + 4 <= file->size; at += 4) {
            const uint32_t word = Turn_Get4(file, at);
            if (word < (uint32_t)file->size && word % 4 == 0)
                script.isPointedTo[word / 4] = 1;
        }
        TurnTexts(&script);
        free(script.isPointedTo);
    }
    Turn_Rest(file, 0, file->size);
}

#endif
