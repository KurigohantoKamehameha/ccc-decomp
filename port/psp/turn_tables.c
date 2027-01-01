#include "turn_kinds.h"

#ifdef TURNS_FILES

#include <string.h>

void Turn_AllWords(TurnFile *file)
{
    Turn_Words(file, 0, file->size / 4);
}

void Turn_AllHalves(TurnFile *file)
{
    Turn_Halves(file, 0, file->size / 2);
}

void Turn_AllBytes(TurnFile *file)
{
    Turn_Bytes(file, 0, file->size);
}

// A table of sounds: three parts with four letters each, and where they are
void Turn_SoundHead(TurnFile *file)
{
    int i;
    Turn_Bytes(file, 0, 4);
    for (i = 0; i < 3; i++) {
        const int part = Turn_Get4(file, 0x10 + i * 4);
        if (part != -1)
            Turn_Bytes(file, part, 4);
    }
    Turn_Rest(file, 0, file->size);
}

void Turn_FieldMesh(TurnFile *file)
{
    Turn_Halves(file, 0x24, 2);
    Turn_Rest(file, 0, file->size);
}

void Turn_Design(TurnFile *file)
{
    const int modelCount = Turn_Get4(file, 4);
    int i;
    for (i = 0; i < modelCount && !file->wrong; i++) {
        Turn_Bytes(file, 0x20 + i * 0x20, 0x1C);
        Turn_Halves(file, 0x20 + i * 0x20 + 0x1C, 2);
    }
    Turn_Rest(file, 0, file->size);
}

void Turn_Routes(TurnFile *file)
{
    const int cellCount = Turn_Get4(file, 4);
    const int routes = Turn_Pointer(file, 0x1C);
    int i;
    for (i = 0; i < cellCount && !file->wrong; i++)
        Turn_Halves(file, Turn_Pointer(file, routes + i * 4), cellCount);
    Turn_Rest(file, 0, file->size);
}

// The animations of a character: a table with names, then the files
void Turn_AnimArchive(TurnFile *file)
{
    const int count = Turn_Get4(file, 4);
    int at = 0x20 + count * 0x80;
    int i;
    Turn_Words(file, 0, 8);
    for (i = 0; i < count && !file->wrong; i++) {
        const int entry = 0x20 + i * 0x80;
        const int size = Turn_Get4(file, entry);
        Turn_Words(file, entry, 1);
        Turn_Bytes(file, entry + 4, 0x7C);
        if (file->wrong)
            return;
        Turn_Part((const char *)file->data + entry + 4, 0, file, at, size);
        at += size;
    }
}

// Texts, each with its number and its length. Returns 0 if the file is something else.
static int TurnTexts(TurnFile *file)
{
    int at = 0;
    while (at + 8 <= file->size && (!at || Turn_Get4(file, at + 4))) {
        const int length = Turn_Get4(file, at + 4);
        if (length <= 0 || length > file->size - at - 8)
            return 0;
        at += 8 + length;
    }
    for (at = 0; at + 8 <= file->size && (!at || Turn_Get4(file, at + 4)); at += 8 + Turn_Get4(file, at + 4)) {
        Turn_Words(file, at, 2);
        Turn_Bytes(file, at + 8, Turn_Get4(file, at + 4));
    }
    return 1;
}

// Every record has a text somewhere, otherwise it is numbers.
typedef struct TableLayout {
    const char *name;
    int first;
    int size;

    struct {
        int at, length;
    } texts[3];
} TableLayout;

static const TableLayout s_Tables[] = {
    {"item_param_01.", 8, 0xE4, {{8, 0x18}, {0x64, 0x80}}},
    {"item_param_04.", 8, 0xB8, {{8, 0x20}, {0x58, 0x60}}},
    {"interface/select/i_move.", 8, 0x44, {{4, 0x40}}},
    {"interface/nameentry/msg.", 8, 0x44, {{4, 0x40}}},
    {"interface/sg/0000.", 0, 0x60, {{0, 0x30}}},
    {"interface/dungeonselect/0000.", 0, 0x90, {{0, 0x60}}},
    // Switches of one byte each
    {"FieldParamList.", 0x10, 0x7C, {{0x10, 4}, {0x48, 4}, {0x68, 4}}},
    {"FieldLoadListTable.", 4, 0x30, {{0, 0x30}}},
    {"event/", 0x10, 0x48, {{4, 0x3C}}},
    {"_resident.", 0x10, 0x40, {{4, 0x3C}}},
    {"dungeon_level_", 0x10, 0x40, {{4, 0x3C}}},
    {"school_area_", 0x10, 0x40, {{4, 0x3C}}},
    {"infomatrix_t_", 4, 1, {{0, 1}}},
    {"infomatrix_d_", 4, 1, {{0, 1}}},
    {"kanzi.", 4, 6, {{2, 4}}},
    {"ruby.", 4, 6, {{2, 4}}},
    {"interface/poem/poem.", 4, 6, {{2, 4}}},
    // The four letters in front make the first record shorter.
    {"interface/sg/sg_", 0, 0x40, {{4, 0x3C}}},
};

static void TurnTable(TurnFile *file, const TableLayout *layout)
{
    int at, i, part;
    Turn_Words(file, 0, layout->first / 4);
    for (at = layout->first; at < file->size; at += layout->size) {
        part = at;
        for (i = 0; i < 3 && layout->texts[i].length; i++) {
            const int text = at + layout->texts[i].at;
            const int left = file->size - text;
            const int length = layout->texts[i].length;
            if (layout->size % 4)
                Turn_Halves(file, part, left >= 0 ? (text - part) / 2 : 0);
            else
                Turn_Rest(file, part, text < file->size ? text : file->size);
            if (left > 0)
                Turn_Bytes(file, text, length < left ? length : left);
            part = text + length;
        }
        Turn_Rest(file, part, at + layout->size < file->size ? at + layout->size : file->size);
    }
}

void Turn_Table(TurnFile *file)
{
    size_t i;
    if (strstr(file->name, "ServentParamTbl.")) {
        int at;
        for (at = 0; at + 70 <= file->size; at += 70)
            Turn_Words(file, at + 0x10, 1);
        Turn_AllHalves(file);
    } else if (strstr(file->name, "paramData/")) {
        Turn_AllHalves(file);
    } else if (strstr(file->name, "treasure_")) {
        int at;
        for (at = 0; at + 4 <= file->size; at += 20)
            Turn_Halves(file, at, 2);
        Turn_Rest(file, 0, file->size);
    } else if (strstr(file->name, "minimap.")) {
        Turn_Words(file, 0, 3);
        Turn_Halves(file, 0xC, 2);
        Turn_Bytes(file, 0x10, file->size - 0x10);
    } else if (strstr(file->name, "shopList.")) {
        int at;
        for (at = 0; at + 0x1C <= file->size; at += 0x1C)
            Turn_Halves(file, at + 0x10, 6);
        Turn_Rest(file, 0, file->size);
    } else if (strstr(file->name, "interface/sg/sg_") && strstr(file->name, "_text")) {
        Turn_AllBytes(file);
    } else {
        for (i = 0; i < sizeof(s_Tables) / sizeof(s_Tables[0]); i++) {
            if (strstr(file->name, s_Tables[i].name)) {
                TurnTable(file, &s_Tables[i]);
                return;
            }
        }
        if (!TurnTexts(file))
            Turn_AllWords(file);
    }
}

#endif
