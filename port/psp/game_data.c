#include "game_data.h"

#include "../platform/platform.h"
#include "address.h"
#include "hash.h"
#include "kernel.h"

#include <stdlib.h>
#include <string.h>

// Places on the PSP
#define BASE 0x08804000u
#define RODATA 0x089A76A0u
#define DATA 0x08A27430u
#define BSS 0x08A2D600u
#define END 0x08B6F504u
#define BSS_SEGMENT 0x229600u

#define FIRST_SEGMENT 0xA0
#define SECTION_SIZE 40
#define SECTION_RELOCATIONS 0x700000A0u
#define RELOCATION_POINTER 2
// The Japanese disc. What follows after this length is only left over from the encryption.
#define GAME_DATA_LENGTH 2858833
#define GOOD_MARK 0x52B7BCA756DCC651ull

// Version 1.0 of the English patch. Its program asks how a name is written and which small letters to use, and both change the executable.
static const uint64_t s_EnglishMarks[] = {0x95FFD7D14A68C768ull, 0x80E9D53C959FBDA6ull, 0xF31929AF33C6D678ull, 0xC0CCC5C09BB6F512ull};

extern const PointedFunction g_PointedFunctions[];
extern const int g_PointedFunctionCount;
extern uint8_t g_PortRodata[];
extern uint8_t g_PortData[];
extern uint8_t g_PortBss[];

static uint32_t Read16(const uint8_t *p)
{
    return p[0] | p[1] << 8;
}

static uint32_t Read32(const uint8_t *p)
{
    return Read16(p) | Read16(p + 2) << 16;
}

GameDataKind GameData_Check(const uint8_t *file, int size)
{
    uint64_t mark;
    size_t i;
    if (size < 64)
        return GAME_DATA_UNKNOWN;
    if (!memcmp(file, "~PSP", 4))
        return GAME_DATA_ENCRYPTED;
    if (memcmp(file, "\177ELF", 4))
        return GAME_DATA_UNKNOWN;
    if (size < GAME_DATA_LENGTH)
        return GAME_DATA_OTHER;
    mark = Hash_Make64(file, GAME_DATA_LENGTH, 0);
    for (i = 0; i < sizeof(s_EnglishMarks) / sizeof(s_EnglishMarks[0]); i++) {
        if (mark == s_EnglishMarks[i])
            return GAME_DATA_ENGLISH;
    }
    return mark == GOOD_MARK ? GAME_DATA_GOOD : GAME_DATA_OTHER;
}

uint8_t *GameData_GetPlace(uint32_t address)
{
    if (address < DATA)
        return g_PortRodata + (address - RODATA);
    if (address < BSS)
        return g_PortData + (address - DATA);
    return g_PortBss + (address - BSS);
}

static void (*FindFunction(uint32_t address))(void)
{
    int low = 0;
    int high = g_PointedFunctionCount;
    while (low < high) {
        const int middle = (low + high) / 2;
        if (g_PointedFunctions[middle].address < address)
            low = middle + 1;
        else
            high = middle;
    }
    return low < g_PointedFunctionCount && g_PointedFunctions[low].address == address ? g_PointedFunctions[low].function : 0;
}

// Other pointers lead into the middle of a function. They belong to its switches, for which every compiler makes its own tables.
static void SetPointer(uint32_t place, uint32_t address)
{
    uint32_t pointer;
    if (address >= RODATA && address < END)
        pointer = Address_Of(GameData_GetPlace(address));
    else
        pointer = Address_OfFunction(FindFunction(address));
    memcpy(GameData_GetPlace(place), &pointer, sizeof(pointer));
}

static void SetPointers(const uint8_t *file, const uint8_t *relocations, uint32_t size)
{
    const uint8_t *end = relocations + size;
    for (; relocations < end; relocations += 8) {
        const uint32_t kind = Read32(relocations + 4);
        const uint32_t from = kind >> 8 & 255 ? BSS_SEGMENT : 0;
        const uint32_t to = kind >> 16 & 255 ? BSS_SEGMENT : 0;
        const uint32_t place = BASE + from + Read32(relocations);
        if ((kind & 255) == RELOCATION_POINTER && place >= RODATA && place < BSS)
            SetPointer(place, Read32(file + FIRST_SEGMENT + (place - BASE)) + BASE + to);
    }
}

static int LoadFile(const char *path, GameDataKind kind)
{
    PlatformFile *file = Platform_Open(PLATFORM_FOLDER_DATA, path, 0);
    const int size = file ? (int)Platform_GetSize(file) : 0;
    uint8_t *data = size >= GAME_DATA_LENGTH ? malloc(size) : 0;
    const uint8_t *section;
    uint32_t i;
    const int isGood = data && Platform_ReadAt(file, 0, data, size) == size && GameData_Check(data, size) == kind;
    if (file)
        Platform_Close(file);
    if (isGood) {
        memcpy(g_PortRodata, data + FIRST_SEGMENT + (RODATA - BASE), DATA - RODATA);
        memcpy(g_PortData, data + FIRST_SEGMENT + (DATA - BASE), BSS - DATA);
        section = data + Read32(data + 32);
        for (i = 0; i < Read16(data + 48); i++, section += SECTION_SIZE) {
            if (Read32(section + 4) == SECTION_RELOCATIONS)
                SetPointers(data, data + Read32(section + 16), Read32(section + 20));
        }
    }
    free(data);
    return isGood;
}

// Both files are there after an installation from both disc images, and only the first one after a single one.
int GameData_Load(GameDataKind kind)
{
    return (kind == GAME_DATA_ENGLISH && LoadFile(GAME_DATA_ENGLISH_PATH, kind)) || LoadFile(GAME_DATA_PATH, kind);
}

static int IsThere(const char *path)
{
    PlatformFile *file = Platform_Open(PLATFORM_FOLDER_DATA, path, 0);
    if (file)
        Platform_Close(file);
    return file != 0;
}

int GameData_HasBothLanguages(void)
{
    static int hasBoth = -1;
    if (hasBoth < 0)
        hasBoth = IsThere(GAME_DATA_ENGLISH_PATH) && IsThere(GAME_DATA_PATH);
    return hasBoth;
}
