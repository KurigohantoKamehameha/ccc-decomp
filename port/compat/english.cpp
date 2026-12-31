#include "english.h"
#include "label_text.h"
#include "own_letters.h"

#include "../platform/platform.h"
#include "../psp/game_data.h"

#include "game/chara_ids.h"
#include "game/file_funcs.h"
#include "game/flag_funcs.h"
#include "game/info_matrix_globals.h"
#include "game/save.h"
#include "game/save_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/tex_ref.h"
#include "game/texture.h"

#include <string.h>

// Where the patch puts its part in the PSP's memory, how long it is, and where its texts start
#define PATCH_NAME "hax/patch.o"
#define PATCH_ADDRESS 0x08FE1D60u
#define PATCH_SIZE 0x27360u
#define PATCH_TEXTS 0x08FE86C4u

#define RUBY_NAME 0x089BE14Cu

#define MARK "!rmap>"
#define MARK_LENGTH 6
#define DIGITS 8
#define FULL_WIDTH 15

// Installed beside the Japanese version it is a file. Otherwise it is in the first pack, and can only be read once that is loaded.
static unsigned char *ReadPatch()
{
    PlatformFile *file = Platform_Open(PLATFORM_FOLDER_DATA, ENGLISH_FOLDER "/pack/PRELOAD.pak/" PATCH_NAME, 0);
    if (!file)
        return (unsigned char *)File_Load(PATCH_NAME, 0, 0, -1, 0, 0);
    unsigned char *patch = (unsigned char *)Platform_NewLowMemory(PATCH_SIZE);
    if (patch && Platform_ReadAt(file, 0, patch, PATCH_SIZE) != PATCH_SIZE) {
        Platform_DeleteLowMemory(patch, PATCH_SIZE);
        patch = 0;
    }
    Platform_Close(file);
    return patch;
}

bool English_HasSmallRuby(void)
{
    // The patch puts another name here for its larger letters.
    return !strcmp((const char *)GameData_GetPlace(RUBY_NAME), "ruby.txb");
}

const char *English_GetText(unsigned int address)
{
    static unsigned char *patch;
    if (address < PATCH_ADDRESS)
        return (const char *)GameData_GetPlace(address);
    if (!patch)
        patch = ReadPatch();
    return patch && address - PATCH_ADDRESS < PATCH_SIZE ? (const char *)patch + (address - PATCH_ADDRESS) : "";
}

static unsigned int ReadDigits(const char *text)
{
    unsigned int value = 0;
    for (int i = 0; i < DIGITS; i++) {
        const char c = text[i];
        value = value << 4 | (unsigned int)(c >= 'a' ? c - 'a' + 10 : c >= 'A' ? c - 'A' + 10 : c - '0');
    }
    return value;
}

const char *English_Follow(const char *text)
{
    if (!text || Language_Get() != LANGUAGE_ENGLISH || strncmp(text, MARK, MARK_LENGTH))
        return text;
    const unsigned int value = ReadDigits(text + MARK_LENGTH + 1);
    switch (text[MARK_LENGTH]) {
    case '!':
        return English_GetText(value);
    case '#':
        return English_GetText(PATCH_TEXTS + value);
    case '@':
        return text + value;
    }
    return text;
}

float English_GetWidth(const char *text)
{
    int width = ENGLISH_LETTER;
    while (*text) {
        const bool isWide = (unsigned char)*text >= 0x80 && text[1];
        width += isWide ? FULL_WIDTH : ENGLISH_LETTER;
        text += isWide ? 2 : 1;
    }
    return (float)width;
}

int English_GetSmallStep(void)
{
    return g_InfoMatrix ? 4 : 5;
}

float English_GetRankStep(int index)
{
    static const float steps[] = {99, 64, 62, 60, 0};
    return steps[index];
}

// The information matrix shows more and more of a servant's name. Its pictures are wider or narrower in English.

#define NAME_WIDTHS 0x08FE4604u
#define SECOND_PART 1

struct Servant {
    // The second word depends on which of three facts are already known.
    bool hasLines;
    short flags[3];
};

static const Servant s_Servants[] = {
    {true, {2145, 2146, 2196}},
    {true, {2157, 2158, 2159}},
    {true, {2175, 2177, 2177}},
    {true, {2169, 2169, 2200}},
    {false, {0}},
    {true, {2141, 2140, 2139}},
    {true, {2151, 2152, 2153}},
};
static const int SERVANT_COUNT = sizeof(s_Servants) / sizeof(s_Servants[0]);

bool English_HasNameLines(int servant)
{
    return Language_Get() == LANGUAGE_ENGLISH && servant >= 0 && servant < SERVANT_COUNT && s_Servants[servant].hasLines;
}

static int GetSecondWidth(int servant, int usual)
{
    if (servant < 0 || servant >= SERVANT_COUNT || !s_Servants[servant].hasLines)
        return usual;
    // The tables have no place for the one servant without parts.
    const int table = servant > 4 ? servant - 1 : servant;
    int known = 0;
    for (int i = 0; i < 3; i++)
        known = known << 1 | (Flag_Get(s_Servants[servant].flags[i]) != 0);
    const unsigned char *width = (const unsigned char *)English_GetText(NAME_WIDTHS) + (table * 8 + known) * 2;
    return (short)(width[0] | width[1] << 8);
}

float English_GetNameWidth(int servant, int part, int entry, int width)
{
    static const struct {
        short entry, width;
        bool isSecond;
    } widths[] = {{0, 0x91, false}, {2, 0x60, true}, {4, 0, false}, {6, 0xB5, false}, {8, 0x53, true}, {10, 0, false}, {12, 0x47, false},
        {14, 0x6D, true}, {16, 0, false}, {18, 0x90, false}, {20, 0x60, true}, {22, 0, false}, {24, 0xA0, false}, {26, 0x66, false},
        {28, 0, false}, {30, 0x78, false}, {32, 0x60, true}, {34, 0x53, false}, {35, 0, false}, {36, 0xB3, false}, {38, 0x60, true},
        {40, 0, false}, {42, 0x65, false}, {44, 0x6B, false}, {46, 0, false}, {48, 0x46, true}};
    for (unsigned int i = 0; i < sizeof(widths) / sizeof(widths[0]); i++) {
        if (widths[i].entry == entry)
            return (float)(widths[i].isSecond && part == SECOND_PART ? GetSecondWidth(servant, widths[i].width) : widths[i].width);
    }
    return (float)width;
}

// The profile screen: how far the bar behind the title of each of the four texts is moved, as the English titles start elsewhere

#define PROFILE_CHOSEN 6

float English_GetProfileOffset(int chara, int row)
{
    static const signed char offsets[][4] = {{0, 0, 0, 0}, {10, -25, -10, 0}, {-15, -8, -30, 0}, {-3, -25, -25, 0}, {-3, -10, -18, 0},
        {-3, 0, -2, 0}, {0, 0, 0, 0}, {-7, -7, -3, 0}, {0, -22, -20, 0}};
    static const signed char chosen[][4] = {{0, -10, -5, -12}, {-17, -27, -20, 0}, {-10, 7, -22, 0}, {-24, -15, -10, 0}};
    if (chara < 0 || chara >= (int)(sizeof(offsets) / sizeof(offsets[0])))
        return 0;
    if (chara != PROFILE_CHOSEN)
        return offsets[chara][row];
    switch (g_Save.chosenServantId) {
    case CHARA_SABER:
        return chosen[0][row];
    case CHARA_ARCHER:
        return chosen[1][row];
    case CHARA_CASTER:
        return chosen[2][row];
    case CHARA_GILGAMESH:
        return chosen[3][row];
    }
    return 0;
}

float English_GetQuestionTop(const char *part, float top)
{
    return !strcmp(part, "qes2_title") ? 20.0f : !strcmp(part, "qes3_title") ? 33.0f : top;
}

// Pictures with letters of the patch, by the numbers of the game
struct Letters {
    int first, last;
};

static const Letters s_Letters[] = {
    // The font for all texts, with a bank for the small letters above them
    {0x200000, 0x20001F}, {0x210000, 0x21001F},
    // The start of the game
    {0x1950004, 0x1950004}, {0x10A0001, 0x10A0005}, {0x10A0007, 0x10A0008}, {0x1050003, 0x1050003}, {0x1050005, 0x1050006},
    {0x105000C, 0x105000C},
    // Options, saving and game over
    {0x13B0004, 0x13B000A}, {0x13B001C, 0x13B001C}, {0x1330006, 0x133000B}, {0x1140003, 0x1140004},
    // Shop, equipment and items
    {0x130000D, 0x130000D}, {0x132000E, 0x132000F}, {0x135000B, 0x135000B},
    // Classes in the status and in the matrix
    {0x136000D, 0x1360011}, {0x136001C, 0x136001E}, {0x1360051, 0x1360052}, {0x13D001A, 0x13D0020},
    // Floors, who speaks, and the questions of the profiles
    {0x26C0001, 0x26C0014}, {0x1C20000, 0x1C20025}, {0x258002D, 0x258002F},
};

static bool IsInPicture(int number, const char *pixels)
{
    const TexRef *picture = TexBank_GetImage(number);
    if (!picture || !(picture->flags & TEX_REF_TEXTURE) || !picture->texture || !picture->texture->image)
        return false;
    const TexImage *image = picture->texture->image;
    return pixels >= (const char *)image->data && pixels < (const char *)image->data + image->size;
}

int English_HasOwnLetters(const void *pixels)
{
    if (Language_Get() != LANGUAGE_ENGLISH)
        return 0;
    if (LabelText_Owns(pixels))
        return 1;
    for (unsigned int i = 0; i < sizeof(s_Letters) / sizeof(s_Letters[0]); i++) {
        for (int number = s_Letters[i].first; number <= s_Letters[i].last; number++) {
            if (IsInPicture(number, (const char *)pixels))
                return 1;
        }
    }
    return 0;
}
