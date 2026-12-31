#include "english_patch.h"

#include "../codec/vcdiff.h"
#include "../modding/zip.h"
#include "../platform/platform.h"
#include "../psp/game_pack.h"
#include "json.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAIN_FILE "ccc.patchfs"
#define MOVIE_FILE "ccc-pmf.patchfs"
#define PATCHFS_MARK "PATCHFS"
#define PATCHFS_HEAD 16
#define PATCHFS_ENTRY 32
#define VERSION "fate-v3"
#define MOST_PATH 512
#define MOST_WORD 32
// The table in the archive counts from here.
#define ARCHIVE_START 2048

// Files with names, such as patch://EBOOT.BIN and cpk://pack/title.pak
typedef struct PatchFs {
    uint8_t *data;
    int size;
} PatchFs;

// A file of the archive that is different and lies in a new place
typedef struct ChangedFile {
    char *name;
    int64_t offset;
    int size;
} ChangedFile;

// Single bytes that are different. A later change counts more.
typedef struct Change {
    int64_t offset;
    int size;
    uint8_t *data;
} Change;

static PatchFs s_Main, s_Movies;
static Archive s_Original;
static ArchiveReader s_Read;
static void *s_Source;
static ChangedFile *s_Files;
static int s_FileCount;
static Change *s_Changes;
static int s_ChangeCount, s_ChangeRoom;
static int s_Options;
// The file that was put together last, because it is read in pieces
static int s_LoadedIndex = -1;
static uint8_t *s_Loaded;

static int EndsWith(const char *text, const char *end)
{
    const size_t length = strlen(text), wanted = strlen(end);
    return length >= wanted && !strcmp(text + length - wanted, end);
}

static uint64_t Read64(const uint8_t *p)
{
    uint64_t value = 0;
    int i;
    for (i = 7; i >= 0; i--)
        value = value << 8 | p[i];
    return value;
}

static int LoadFromZip(const Zip *zip, const char *name, PatchFs *files)
{
    int i;
    for (i = 0; i < zip->count; i++) {
        if (!EndsWith(zip->entries[i].name, name))
            continue;
        files->data = Zip_Load(zip, &zip->entries[i]);
        files->size = (int)zip->entries[i].size;
        return files->data && files->size > PATCHFS_HEAD && !memcmp(files->data, PATCHFS_MARK, sizeof(PATCHFS_MARK));
    }
    return 0;
}

static const uint8_t *FindIn(const PatchFs *files, const char *name, int *size)
{
    const uint8_t *data = files->data;
    const uint64_t whole = (uint64_t)files->size;
    const uint32_t count = (uint32_t)Read64(data + 8), others = (uint32_t)(Read64(data + 8) >> 32);
    const size_t length = strlen(name) + 1;
    uint64_t at = PATCHFS_HEAD + (uint64_t)others * 8;
    uint32_t i;
    for (i = 0; i < count && at + PATCHFS_ENTRY <= whole; i++, at += PATCHFS_ENTRY) {
        const uint64_t nameAt = Read64(data + at), start = Read64(data + at + 8), end = start + Read64(data + at + 16);
        if (nameAt >= whole || length > whole - nameAt || memcmp(data + nameAt, name, length))
            continue;
        if (start > end || end > whole)
            return 0;
        *size = (int)(end - start);
        return data + start;
    }
    return 0;
}

static const uint8_t *Find(const char *kind, const char *name, int *size)
{
    char path[MOST_PATH];
    const uint8_t *found;
    snprintf(path, sizeof(path), "%s%s", kind, name);
    found = FindIn(&s_Main, path, size);
    return found ? found : FindIn(&s_Movies, path, size);
}

// A copy that ends like a text, to be freed by the caller
static char *LoadText(const char *name)
{
    int size;
    const uint8_t *data = Find("patch://", name, &size);
    char *text = data ? malloc((size_t)size + 1) : 0;
    if (text) {
        memcpy(text, data, (size_t)size);
        text[size] = 0;
    }
    return text;
}

int EnglishPatch_Check(const char *path)
{
    PlatformFile *file = Platform_Open(PLATFORM_FOLDER_NONE, path, 0);
    int isPatch = 0, i;
    Zip zip;
    if (file && !Zip_Open(&zip, file)) {
        Platform_Close(file);
        file = 0;
    }
    if (!file)
        return 0;
    for (i = 0; i < zip.count; i++)
        isPatch |= EndsWith(zip.entries[i].name, "/" MAIN_FILE) || !strcmp(zip.entries[i].name, MAIN_FILE);
    Zip_Close(&zip);
    return isPatch;
}

// Takes over the data.
static int AddChange(int64_t offset, uint8_t *data, int size)
{
    if (data && s_ChangeCount == s_ChangeRoom) {
        const int room = s_ChangeRoom ? s_ChangeRoom * 2 : 1024;
        Change *more = realloc(s_Changes, (size_t)room * sizeof(*more));
        if (more) {
            s_Changes = more;
            s_ChangeRoom = room;
        }
    }
    if (!data || s_ChangeCount == s_ChangeRoom) {
        free(data);
        return 0;
    }
    s_Changes[s_ChangeCount++] = (Change){offset, size, data};
    return 1;
}

// The archive has its numbers with the highest byte first.
static int AddNumbers(const char *places, int64_t number, int size)
{
    int isFine = 1, i;
    for (places = Json_First(places); places && isFine; places = Json_Next(places)) {
        uint8_t *data = malloc((size_t)size);
        for (i = 0; data && i < size; i++)
            data[i] = (uint8_t)((uint64_t)number >> (size - 1 - i) * 8);
        isFine = AddChange(Json_GetNumber(places), data, size);
    }
    return isFine;
}

static int ReadManifest(void)
{
    char *text = LoadText("cpk-manifest.json");
    const char *entry;
    int count = 0, isFine = text != 0;
    for (entry = Json_First(text); entry; entry = Json_Next(entry))
        count++;
    s_Files = calloc((size_t)count + 1, sizeof(*s_Files));
    for (entry = Json_First(text); entry && s_Files && isFine; entry = Json_Next(entry)) {
        ChangedFile *file = &s_Files[s_FileCount];
        char name[MOST_PATH];
        isFine = Json_GetText(Json_Find(entry, "relPath"), name, sizeof(name)) != 0;
        file->name = isFine ? malloc(strlen(name) + 1) : 0;
        file->offset = Json_GetNumber(Json_Find(entry, "offset"));
        file->size = (int)Json_GetNumber(Json_Find(entry, "size"));
        isFine = file->name && file->offset >= 0 && file->size >= 0 && !Json_First(Json_Find(entry, "writeNewFileNameAt")) &&
                 AddNumbers(Json_Find(entry, "writeNewSizeAt"), file->size, 4) &&
                 AddNumbers(Json_Find(entry, "writeNewOffsetAt"), file->offset - ARCHIVE_START, 8);
        if (file->name) {
            strcpy(file->name, name);
            s_FileCount++;
        }
    }
    free(text);
    return isFine && s_Files && s_FileCount;
}

static uint8_t *Patch(const uint8_t *patch, int patchSize, const uint8_t *original, int size, int wanted)
{
    int newSize = 0;
    uint8_t *data = patch ? Vcdiff_Apply(patch, patchSize, original, size, &newSize) : 0;
    if (data && newSize != wanted) {
        free(data);
        data = 0;
    }
    return data;
}

static const uint8_t *LoadChangedFile(int index)
{
    const ChangedFile *file = &s_Files[index];
    const ArchiveFile *stored = Archive_Find(&s_Original, file->name);
    const uint8_t *patch;
    uint8_t *original, *plain;
    int size, patchSize = 0;
    if (index == s_LoadedIndex)
        return s_Loaded;
    free(s_Loaded);
    s_Loaded = 0;
    s_LoadedIndex = -1;
    original = stored ? Archive_Load(&s_Original, stored, &size) : 0;
    if (original && GamePack_IsCompressed(original, size)) {
        plain = GamePack_Decompress(original, size, &size);
        free(original);
        original = plain;
    }
    if (!original)
        return 0;
    patch = Find("cpk://", file->name, &patchSize);
    s_Loaded = Patch(patch, patchSize, original, size, file->size);
    free(original);
    if (s_Loaded)
        s_LoadedIndex = index;
    return s_Loaded;
}

// Copies what two pieces have in common.
static void Overlay(uint8_t *to, int64_t offset, int size, const uint8_t *from, int64_t fromOffset, int fromSize)
{
    const int64_t start = offset > fromOffset ? offset : fromOffset;
    const int64_t end = offset + size < fromOffset + fromSize ? offset + size : fromOffset + fromSize;
    if (start < end)
        memcpy(to + (start - offset), from + (start - fromOffset), (size_t)(end - start));
}

int EnglishPatch_ReadArchive(void *unused, int64_t offset, void *to, int size)
{
    int got = s_Read(s_Source, offset, to, size);
    int i;
    (void)unused;
    // The patched archive is longer.
    got = got < 0 ? 0 : got;
    memset((uint8_t *)to + got, 0, (size_t)(size - got));
    for (i = 0; i < s_FileCount; i++) {
        const ChangedFile *file = &s_Files[i];
        const uint8_t *data;
        if (offset >= file->offset + file->size || file->offset >= offset + size)
            continue;
        data = LoadChangedFile(i);
        if (!data)
            return 0;
        Overlay(to, offset, size, data, file->offset, file->size);
    }
    for (i = 0; i < s_ChangeCount; i++)
        Overlay(to, offset, size, s_Changes[i].data, s_Changes[i].offset, s_Changes[i].size);
    return size;
}

// The names a player can choose are written over the others: a word at many places, and a few pictures.
static const char *FindNames(const char *names, const char *group)
{
    return Json_Find(Json_First(names) ? names : 0, group);
}

static uint8_t *MakeWord(const char *pattern, int *size)
{
    char word[MOST_WORD];
    const int length = Json_GetText(Json_Find(pattern, "replaceWith"), word, sizeof(word));
    const int cleared = (int)Json_GetNumber(Json_Find(pattern, "clearSize"));
    uint8_t *data = 0;
    if (length && cleared >= 0 && cleared <= MOST_WORD) {
        *size = length > cleared ? length : cleared;
        data = calloc(1, (size_t)*size);
        if (data)
            memcpy(data, word, (size_t)length);
    }
    return data;
}

static int AddNames(const char *names, const char *group)
{
    const char *part = FindNames(names, group);
    const char *pattern, *place;
    int isFine = part != 0;
    for (pattern = Json_First(Json_Find(part, "patterns")); pattern && isFine; pattern = Json_Next(pattern)) {
        for (place = Json_First(Json_Find(pattern, "offsets")); place && isFine; place = Json_Next(place)) {
            int size = 0;
            uint8_t *data = MakeWord(pattern, &size);
            isFine = AddChange(Json_GetNumber(place), data, size);
        }
    }
    for (pattern = Json_First(Json_Find(part, "pakFiles")); pattern && isFine; pattern = Json_Next(pattern)) {
        char name[MOST_PATH];
        const int64_t offset = Json_GetNumber(Json_Find(pattern, "offset"));
        const int size = (int)Json_GetNumber(Json_Find(pattern, "size"));
        uint8_t *before = size > 0 ? malloc((size_t)size) : 0;
        const uint8_t *patch = 0;
        int patchSize = 0;
        if (Json_GetText(Json_Find(pattern, "patchPath"), name, sizeof(name)))
            patch = Find("", name, &patchSize);
        isFine = before && patch && EnglishPatch_ReadArchive(0, offset, before, size) == size &&
                 AddChange(offset, Patch(patch, patchSize, before, size, size), size);
        free(before);
    }
    return isFine;
}

int EnglishPatch_Open(const char *path, int options, ArchiveReader read, void *source)
{
    PlatformFile *file = Platform_Open(PLATFORM_FOLDER_NONE, path, 0);
    char *version, *names;
    int isFine;
    Zip zip;
    EnglishPatch_Close();
    if (!file || !Zip_Open(&zip, file)) {
        if (file)
            Platform_Close(file);
        return 0;
    }
    isFine = LoadFromZip(&zip, MAIN_FILE, &s_Main) && LoadFromZip(&zip, MOVIE_FILE, &s_Movies);
    Zip_Close(&zip);
    s_Read = read;
    s_Source = source;
    s_Options = options;
    if (isFine) {
        version = LoadText("module-version.meta");
        names = LoadText("name-replacements.json");
        isFine = version && names && !strcmp(version, VERSION) && Archive_Open(&s_Original, read, source) && ReadManifest();
        // In the order of the patch's own program
        if (isFine && options & PATCH_MELTRYLLIS)
            isFine = AddNames(names, "Meltryllis");
        if (isFine && options & PATCH_MAESTRO)
            isFine = AddNames(names, "Maestro");
        free(version);
        free(names);
    }
    if (!isFine)
        EnglishPatch_Close();
    return isFine;
}

void EnglishPatch_Close(void)
{
    int i;
    for (i = 0; i < s_FileCount; i++)
        free(s_Files[i].name);
    for (i = 0; i < s_ChangeCount; i++)
        free(s_Changes[i].data);
    free(s_Files);
    free(s_Changes);
    free(s_Loaded);
    free(s_Main.data);
    free(s_Movies.data);
    if (s_Original.files)
        Archive_Close(&s_Original);
    memset(&s_Original, 0, sizeof(s_Original));
    memset(&s_Main, 0, sizeof(s_Main));
    memset(&s_Movies, 0, sizeof(s_Movies));
    s_Files = 0;
    s_Changes = 0;
    s_Loaded = 0;
    s_FileCount = s_ChangeCount = s_ChangeRoom = 0;
    s_LoadedIndex = -1;
}

static int ReplaceNames(const char *names, const char *group, uint8_t *data, int size)
{
    const char *pattern, *place;
    for (pattern = Json_First(Json_Find(FindNames(names, group), "patterns")); pattern; pattern = Json_Next(pattern)) {
        int length = 0;
        uint8_t *word = MakeWord(pattern, &length);
        for (place = Json_First(Json_Find(pattern, "offsets")); place && word; place = Json_Next(place)) {
            const int64_t offset = Json_GetNumber(place);
            if (offset < 0 || offset > size - length)
                break;
            memcpy(data + offset, word, (size_t)length);
        }
        free(word);
        if (!word || place)
            return 0;
    }
    return 1;
}

uint8_t *EnglishPatch_Apply(const char *name, const uint8_t *original, int size, int *newSize)
{
    int patchSize;
    const uint8_t *patch = Find("patch://", name, &patchSize);
    uint8_t *data = patch ? Vcdiff_Apply(patch, patchSize, original, size, newSize) : 0;
    char *names = data && !strcmp(name, "EBOOT.BIN") ? LoadText("name-replacements.json") : 0;
    if (names && ((s_Options & PATCH_MELTRYLLIS && !ReplaceNames(names, "Meltryllis-EBOOT", data, *newSize)) ||
                     (s_Options & PATCH_SMALL_RUBY && !ReplaceNames(names, "LowResRuby-EBOOT", data, *newSize)))) {
        free(data);
        data = 0;
    }
    free(names);
    return data;
}
