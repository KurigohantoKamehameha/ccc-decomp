#include "../compat/turn.h"

#include "turn_kinds.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef TURNS_FILES

#define NAME_SIZE 64
#define HAS_NAMES 0x80000000u

static const struct {
    const char *extension;
    TurnKind kind;
} s_Kinds[] = {
    {".im", Turn_Model},
    {".imm", Turn_Motion},
    {".imta", Turn_UvAnim},
    {".imma", Turn_ColorAnim},
    {".impt", Turn_MaterialAnim},
    {".mot", Turn_LayoutMotion},
    {".fcb", Turn_AnimArchive},
    {".efp", Turn_EffectPack},
    {".efc", Turn_EffectPack},
    {".phd", Turn_SoundHead},
    {".fld", Turn_FieldMesh},
    {".des", Turn_Design},
    {".nav", Turn_Routes},
    {".fdw", Turn_AllWords},
    {".cpxb", Turn_AllWords},
    {".bin", Turn_Table},
    {".dat", Turn_Script},
    {".pbd", Turn_AllBytes},
    {".png", Turn_AllBytes},
    {".sjis", Turn_AllBytes},
};

// The entries of some packs have no names, or names that say something else.
static const struct {
    const char *extension;
    TurnKind named;
    TurnKind unnamed;
} s_Packs[] = {
    {".pak", 0, 0},
    {".txb", Turn_Texture, Turn_Texture},
    {".mob", 0, Turn_LayoutMotion},
    {".tab", 0, 0},
    {".bnk", Turn_Camera, Turn_Camera},
};

unsigned int Turn_Read4(const void *data)
{
    const uint8_t *p = data;
    return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24;
}

static int IsInside(const TurnFile *file, int at, int count, int size)
{
    return at >= 0 && count >= 0 && at <= file->size && count <= (file->size - at) / size;
}

uint32_t Turn_Get4(const TurnFile *file, int at)
{
    const uint8_t *p = file->data + at;
    if (!IsInside(file, at, 1, 4))
        return 0;
    return file->known[at] == TURN_NUMBER ? (uint32_t)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3] : Turn_Read4(p);
}

int Turn_Get2(const TurnFile *file, int at)
{
    const uint8_t *p = file->data + at;
    if (!IsInside(file, at, 1, 2))
        return 0;
    return file->known[at] == TURN_NUMBER ? p[0] << 8 | p[1] : p[0] | p[1] << 8;
}

static int CanTurn(TurnFile *file, int at, int count, int size)
{
    if (IsInside(file, at, count, size))
        return 1;
    if (!file->wrong)
        fprintf(stderr, "%s: no numbers at 0x%X\n", file->name, at);
    file->wrong = 1;
    return 0;
}

void Turn_Words(TurnFile *file, int at, int count)
{
    if (!CanTurn(file, at, count, 4))
        return;
    for (; count; count--, at += 4) {
        uint8_t *p = file->data + at;
        const uint8_t first = p[0];
        const uint8_t second = p[1];
        if (file->known[at])
            continue;
        p[0] = p[3];
        p[1] = p[2];
        p[2] = second;
        p[3] = first;
        memset(file->known + at, TURN_NUMBER, 4);
    }
}

void Turn_Halves(TurnFile *file, int at, int count)
{
    if (!CanTurn(file, at, count, 2))
        return;
    for (; count; count--, at += 2) {
        uint8_t *p = file->data + at;
        const uint8_t first = p[0];
        if (file->known[at])
            continue;
        p[0] = p[1];
        p[1] = first;
        memset(file->known + at, TURN_NUMBER, 2);
    }
}

void Turn_Bytes(TurnFile *file, int at, int count)
{
    if (CanTurn(file, at, count, 1))
        memset(file->known + at, TURN_BYTES, count);
}

void Turn_Rest(TurnFile *file, int at, int end)
{
    for (; at + 4 <= end; at += 4) {
        if (!file->known[at] && !file->known[at + 1] && !file->known[at + 2] && !file->known[at + 3])
            Turn_Words(file, at, 1);
    }
}

int Turn_Pointer(TurnFile *file, int at)
{
    const int distance = Turn_Get4(file, at);
    Turn_Words(file, at, 1);
    return distance ? at + distance : 0;
}

int Turn_HasExtension(const char *name, const char *extension)
{
    const char *dot = strrchr(name, '.');
    if (!dot)
        return 0;
    for (; *dot && *extension; dot++, extension++) {
        const char c = *dot >= 'A' && *dot <= 'Z' ? *dot - 'A' + 'a' : *dot;
        if (c != *extension)
            return 0;
    }
    return *dot == *extension;
}

static TurnKind FindKind(const char *name)
{
    size_t i;
    for (i = 0; i < sizeof(s_Kinds) / sizeof(s_Kinds[0]); i++) {
        if (Turn_HasExtension(name, s_Kinds[i].extension))
            return s_Kinds[i].kind;
    }
    return 0;
}

static int TurnPack(TurnFile *file)
{
    TurnKind named, unnamed;
    uint32_t count;
    int i, at, hasNames;
    for (i = 0; !Turn_HasExtension(file->name, s_Packs[i].extension); i++) {
        if (i == sizeof(s_Packs) / sizeof(s_Packs[0]) - 1)
            return 0;
    }
    named = s_Packs[i].named;
    unnamed = s_Packs[i].unnamed;
    if (file->size < 4)
        return 1;
    count = Turn_Get4(file, 0);
    hasNames = (count & HAS_NAMES) != 0;
    count &= ~HAS_NAMES;
    Turn_Words(file, 0, 1 + count);
    if (file->wrong)
        return 1;
    at = (4 + 4 * count + 15) & ~15;
    for (i = 0; i < (int)count; i++) {
        const int size = Turn_Get4(file, 4 + 4 * i);
        char name[NAME_SIZE + 1] = "";
        if (hasNames) {
            Turn_Bytes(file, at, NAME_SIZE);
            if (file->wrong)
                return 1;
            memcpy(name, file->data + at, NAME_SIZE);
            at += NAME_SIZE;
        }
        Turn_Part(name[0] ? name : file->name, hasNames ? named : unnamed, file, at, size);
        at += size;
    }
    return 1;
}

static void TurnOne(TurnFile *file, TurnKind kind)
{
    if (!kind && TurnPack(file))
        return;
    if (!kind)
        kind = FindKind(file->name);
    if (kind)
        kind(file);
#ifdef TURN_CHECK
    Turn_CheckPart(file);
#endif
}

void Turn_Part(const char *name, TurnKind kind, TurnFile *whole, int at, int size)
{
    TurnFile part = {name, whole->data + at, whole->known + at, size, 0};
    if (size && CanTurn(whole, at, size, 1))
        TurnOne(&part, kind);
}

void Turn_File(const char *name, void *data, int size)
{
    TurnFile file = {name, data, 0, size, 0};
    if (size <= 0)
        return;
    file.known = calloc(1, size);
    if (!file.known) {
        fprintf(stderr, "%s: no memory to turn its numbers\n", name);
        return;
    }
    TurnOne(&file, 0);
#ifdef TURN_CHECK
    Turn_Check(&file);
#endif
    free(file.known);
}

#endif
