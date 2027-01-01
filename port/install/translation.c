#include "translation.h"

#include "../platform/platform.h"
#include "../psp/game_data.h"
#include "../setup/setup.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHUNK 0x100000
#define PACK_NAME 64
#define HAS_NAMES 0x80000000u
#define PATH_SIZE 512

static const char s_CannotRead[] = "The disc image cannot be read to its end. It may be damaged.";
static const char s_CannotWrite[] = "The data could not be written. Is the drive full? A translation needs about 160 MB.";

// Of the translation that is installed now
static const char *s_Folder;

static uint32_t Read32(const uint8_t *p)
{
    return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24;
}

static const char *Save(const char *name, const char *part, const uint8_t *data, int size)
{
    char path[PATH_SIZE];
    PlatformFile *file;
    int isGood;
    if (snprintf(path, sizeof(path), "%s/%s%s%s", s_Folder, name, part ? "/" : "", part ? part : "") >= (int)sizeof(path) ||
        strstr(path, ".."))
        return s_CannotRead;
    file = Platform_Open(PLATFORM_FOLDER_DATA, path, 1);
    if (!file)
        return s_CannotWrite;
    isGood = Platform_Write(file, data, size) == size;
    isGood &= Platform_Close(file);
    return isGood ? 0 : s_CannotWrite;
}

// A pack: the number of files, the size of each, and from the next place that can be divided by 16 on every file behind its name
typedef struct Pack {
    const uint8_t *data;
    int size;
    int count;
    // The one that is read next, and where its name is
    int index;
    int64_t at;
} Pack;

static int OpenPack(Pack *pack, const uint8_t *data, int size)
{
    const uint32_t count = size >= 4 ? Read32(data) : 0;
    pack->data = data;
    pack->size = size;
    pack->count = (int)(count & ~HAS_NAMES);
    pack->index = 0;
    pack->at = ((int64_t)pack->count * 4 + 4 + 15) & ~15;
    return count & HAS_NAMES && pack->at <= size;
}

static const uint8_t *TakePart(Pack *pack, const char **name, int *size)
{
    const uint8_t *data = pack->data + pack->at;
    if (pack->index == pack->count)
        return 0;
    *size = (int)Read32(pack->data + 4 + pack->index * 4);
    if (*size < 0 || pack->at + PACK_NAME + *size > pack->size || !memchr(data, 0, PACK_NAME))
        return 0;
    *name = (const char *)data;
    pack->index++;
    pack->at += PACK_NAME + *size;
    return data + PACK_NAME;
}

// The files are nearly always in the same order, so the search begins where the last one ended.
static const uint8_t *FindPart(Pack *pack, const char *wanted, int *size)
{
    int i;
    for (i = 0; i <= pack->count; i++) {
        const char *name;
        const uint8_t *data = TakePart(pack, &name, size);
        if (!data)
            OpenPack(pack, pack->data, pack->size);
        else if (!strcmp(name, wanted))
            return data;
    }
    return 0;
}

static int IsPack(const char *name)
{
    const char *end = strrchr(name, '.');
    return end && tolower((unsigned char)end[1]) == 'p' && tolower((unsigned char)end[2]) == 'a' && tolower((unsigned char)end[3]) == 'k' &&
           !end[4];
}

static const char *SaveChanges(const char *name, const uint8_t *before, int oldSize, const uint8_t *after, int size)
{
    Pack old, pack;
    const char *problem = 0;
    const char *part;
    const uint8_t *data;
    int partSize, oldPartSize;
    if (size == oldSize && !memcmp(before, after, (size_t)size))
        return 0;
    if (!IsPack(name) || !OpenPack(&old, before, oldSize) || !OpenPack(&pack, after, size))
        return Save(name, 0, after, size);
    while (!problem && (data = TakePart(&pack, &part, &partSize))) {
        const uint8_t *same = FindPart(&old, part, &oldPartSize);
        if (!same || oldPartSize != partSize || memcmp(same, data, (size_t)partSize))
            problem = Save(name, part, data, partSize);
    }
    return problem;
}

// Most files are the same byte for byte and need not be decompressed for that.
static int IsStoredTheSame(const Archive *a, const ArchiveFile *x, const Archive *b, const ArchiveFile *y, uint8_t *chunks)
{
    int at;
    if (x->size != y->size)
        return 0;
    for (at = 0; at < x->size; at += CHUNK) {
        const int size = x->size - at < CHUNK ? x->size - at : CHUNK;
        if (a->read(a->source, x->offset + at, chunks, size) != size || b->read(b->source, y->offset + at, chunks + CHUNK, size) != size ||
            memcmp(chunks, chunks + CHUNK, (size_t)size))
            return 0;
    }
    return 1;
}

static const char *CompareFile(const Archive *japanese, const Archive *translated, const ArchiveFile *file, uint8_t *chunks)
{
    const ArchiveFile *original = Archive_Find(japanese, file->name);
    const char *problem = 0;
    uint8_t *before, *after;
    int oldSize = 0;
    int size = 0;
    if (original && IsStoredTheSame(japanese, original, translated, file, chunks))
        return 0;
    before = original ? Archive_Load(japanese, original, &oldSize) : 0;
    after = Archive_Load(translated, file, &size);
    if (!after || (original && !before))
        problem = s_CannotRead;
    else if (before)
        problem = SaveChanges(file->name, before, oldSize, after, size);
    else
        problem = Save(file->name, 0, after, size);
    free(before);
    free(after);
    return problem;
}

static void RemoveEntry(void *argument, const char *name, int isFolder)
{
    char path[PATH_SIZE];
    if (name[0] == '.' || snprintf(path, sizeof(path), "%s/%s", (const char *)argument, name) >= (int)sizeof(path))
        return;
    if (isFolder)
        Platform_ListFolder(PLATFORM_FOLDER_DATA, path, RemoveEntry, path);
    else
        Platform_Remove(PLATFORM_FOLDER_DATA, path);
}

void Translation_Remove(Language language)
{
    char path[PATH_SIZE];
    const char *folder = GameData_GetFolder(language);
    // Without the executable the rest does not count, so that goes first.
    snprintf(path, sizeof(path), "%s/" TRANSLATED_EXECUTABLE, folder);
    Platform_Remove(PLATFORM_FOLDER_DATA, path);
    Platform_ListFolder(PLATFORM_FOLDER_DATA, folder, RemoveEntry, (void *)folder);
}

const char *Translation_Install(Language language, ArchiveReader readJapanese, void *japanese, ArchiveReader readTranslated, void *source)
{
    static const char *const texts[LANGUAGE_COUNT] = {0, "Installing the English version", "Installing the Chinese version"};
    Archive old, translated;
    const char *problem = 0;
    uint8_t *chunks = malloc(2 * CHUNK);
    int64_t total = 1;
    int64_t done = 0;
    int i;
    int percent = -1;
    const int hasOld = Archive_Open(&old, readJapanese, japanese);
    const int hasTranslated = Archive_Open(&translated, readTranslated, source);
    s_Folder = GameData_GetFolder(language);
    if (!chunks || !hasOld || !hasTranslated)
        problem = "GAME.DNS cannot be read. Is it still encrypted on this disc image?";
    for (i = 0; i < translated.count; i++)
        total += translated.files[i].size;
    for (i = 0; i < translated.count && !problem; i++) {
        problem = CompareFile(&old, &translated, &translated.files[i], chunks);
        done += translated.files[i].size;
        if (!problem && percent != (int)(done * 100 / total)) {
            percent = (int)(done * 100 / total);
            if (!Setup_ShowProgress(texts[language], percent))
                problem = "The installation was cancelled.";
        }
    }
    Archive_Close(&old);
    Archive_Close(&translated);
    free(chunks);
    return problem;
}
