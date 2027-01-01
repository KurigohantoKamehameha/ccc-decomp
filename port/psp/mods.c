#include "mods.h"

#include "../modding/game_texture.h"
#include "../modding/zip.h"
#include "../codec/png.h"
#include "game_pack.h"
#include "kernel.h"
#include "letters.h"
#include "pack.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define MOST_MODS 64
#define MOST_PATH 512
#define MOST_DEPTH 8
#define TEXTURES "textures"
#define ZIP_END ".zip"
#define MOST_KEPT (64 << 20)

// The name is a part of the path, in lower case, as the game's archive does not care about it either.
typedef struct ModFile {
    PlatformFolder folder;
    char *path;
    char *name;
    int order;
    // In a mod that is a ZIP file
    const Zip *zip;
    const ZipEntry *zipped;
} ModFile;

typedef struct BuiltPack {
    struct BuiltPack *next;
    char *name;
    uint8_t *data;
    int size;
    int users;
} BuiltPack;

typedef struct Search {
    PlatformFolder folder;
    char path[MOST_PATH];
    int depth;
    int nameAt;
    int order;
} Search;

static ModFile *s_Files;
static int s_FileCount, s_FileRoom;
static BuiltPack *s_Packs;
static char *s_ModNames[MOST_MODS];
static int s_ModCount;

// Compares without a difference between upper and lower case, up to a length.
static int CompareNames(const char *a, const char *b, size_t length)
{
    for (; length && *a && tolower((unsigned char)*a) == tolower((unsigned char)*b); length--, a++, b++) {
    }
    return length ? tolower((unsigned char)*a) - tolower((unsigned char)*b) : 0;
}

static int CompareFiles(const void *a, const void *b)
{
    const ModFile *x = a;
    const ModFile *y = b;
    const int byName = CompareNames(x->name, y->name, MOST_PATH);
    return byName ? byName : x->order - y->order;
}

static int CompareMods(const void *a, const void *b)
{
    return CompareNames(*(char *const *)a, *(char *const *)b, MOST_PATH);
}

// Searching

static ModFile *AddFile(PlatformFolder folder, const char *path, int nameAt, int order)
{
    ModFile *more;
    if (s_FileCount == s_FileRoom) {
        more = realloc(s_Files, (s_FileRoom ? s_FileRoom * 2 : 64) * sizeof(*more));
        if (!more)
            return 0;
        s_FileRoom = s_FileRoom ? s_FileRoom * 2 : 64;
        s_Files = more;
    }
    more = &s_Files[s_FileCount];
    memset(more, 0, sizeof(*more));
    more->path = strdup(path);
    more->name = more->path + nameAt;
    more->folder = folder;
    more->order = order;
    s_FileCount += more->path != 0;
    return more->path ? more : 0;
}

static void TakeEntry(void *argument, const char *name, int isFolder)
{
    Search *search = argument;
    const size_t length = strlen(search->path);
    if (name[0] == '.' || length + strlen(name) + 2 > sizeof(search->path))
        return;
    strcat(strcat(search->path, "/"), name);
    if (isFolder) {
        if (search->depth < MOST_DEPTH) {
            search->depth++;
            Platform_ListFolder(search->folder, search->path, TakeEntry, search);
            search->depth--;
        }
    } else {
        AddFile(search->folder, search->path, search->nameAt, search->order);
    }
    search->path[length] = 0;
}

// A texture pack is no mod, although it lies in the same folder.
static int IsZip(const char *name)
{
    const size_t length = strlen(name);
    return length > strlen(ZIP_END) && !CompareNames(name + length - strlen(ZIP_END), ZIP_END, MOST_PATH) &&
           CompareNames(name, PACK_FILE, MOST_PATH);
}

// Where the game's own folders start. Many people pack their files together with the folder these lie in.
static int FindGameFolder(const char *path)
{
    static const char *const folders[] = {"pack/", "sound/", "cv/", "saveutil/", "psp_game/"};
    const char *part = path;
    size_t i;
    while (part) {
        for (i = 0; i < sizeof(folders) / sizeof(folders[0]); i++) {
            if (!CompareNames(part, folders[i], strlen(folders[i])))
                return (int)(part - path);
        }
        part = strchr(part, '/');
        part = part ? part + 1 : 0;
    }
    return -1;
}

static void TakeMod(void *argument, const char *name, int isFolder)
{
    (void)argument;
    if (name[0] != '.' && s_ModCount < MOST_MODS && (isFolder ? CompareNames(name, TEXTURES, MOST_PATH) != 0 : IsZip(name)))
        s_ModNames[s_ModCount++] = strdup(name);
}

static void TakeFiles(PlatformFolder folder, const char *name, int order)
{
    const int before = s_FileCount;
    Search search = {folder, {0}, 0, 0, 0};
    strncpy(search.path, name, sizeof(search.path) - 1);
    search.nameAt = (int)strlen(search.path) + 1;
    search.order = order;
    Platform_ListFolder(folder, search.path, TakeEntry, &search);
    Kernel_Log("mod %s: %d files", name, s_FileCount - before);
}

// The ZIP file stays open while the game runs.
static void TakeZip(const char *name, int order)
{
    PlatformFile *file = Platform_Open(PLATFORM_FOLDER_MODS, name, 0);
    Zip *zip = file ? malloc(sizeof(*zip)) : 0;
    int i;
    if (!zip || !Zip_Open(zip, file)) {
        Kernel_Log("mod %s cannot be read", name);
        if (file)
            Platform_Close(file);
        free(zip);
        return;
    }
    for (i = 0; i < zip->count; i++) {
        const int nameAt = FindGameFolder(zip->entries[i].name);
        ModFile *added = nameAt < 0 ? 0 : AddFile(PLATFORM_FOLDER_MODS, zip->entries[i].name, nameAt, order);
        if (added) {
            added->zip = zip;
            added->zipped = &zip->entries[i];
        }
    }
    Kernel_Log("mod %s: %d files", name, zip->count);
}

void Mods_Start(const char *base)
{
    int i;
    Platform_ListFolder(PLATFORM_FOLDER_MODS, "", TakeMod, 0);
    qsort(s_ModNames, s_ModCount, sizeof(s_ModNames[0]), CompareMods);
    if (base)
        TakeFiles(PLATFORM_FOLDER_DATA, base, -1);
    for (i = 0; i < s_ModCount; i++)
        if (IsZip(s_ModNames[i]))
            TakeZip(s_ModNames[i], i);
        else
            TakeFiles(PLATFORM_FOLDER_MODS, s_ModNames[i], i);
    if (s_FileCount)
        qsort(s_Files, s_FileCount, sizeof(s_Files[0]), CompareFiles);
}

// Finding

static int FindFirst(const char *name)
{
    int low = 0;
    int high = s_FileCount;
    while (low < high) {
        const int middle = (low + high) / 2;
        if (CompareNames(s_Files[middle].name, name, MOST_PATH) < 0)
            low = middle + 1;
        else
            high = middle;
    }
    return low;
}

// The last one of the same name counts.
static const ModFile *FindName(const char *name)
{
    const ModFile *found = 0;
    int i;
    for (i = FindFirst(name); i < s_FileCount && !CompareNames(s_Files[i].name, name, MOST_PATH); i++)
        found = &s_Files[i];
    return found;
}

// Sounds may also be WAV files, because hardly any program writes the game's own format.
static const ModFile *FindFile(const char *name)
{
    const ModFile *found = FindName(name);
    const ModFile *wave;
    const size_t length = strlen(name);
    char other[MOST_PATH];
    if (length < 4 || length >= sizeof(other) || CompareNames(name + length - 4, ".at3", 5))
        return found;
    strcpy(other, name);
    strcpy(other + length - 4, ".wav");
    wave = FindName(other);
    return !found || (wave && wave->order > found->order) ? wave : found;
}

static const ModFile *FindPart(const char *pack, const char *part)
{
    char name[MOST_PATH];
    if (strlen(pack) + strlen(part) + 2 > sizeof(name))
        return 0;
    strcat(strcat(strcpy(name, pack), "/"), part);
    return FindFile(name);
}

static int HasParts(const char *name)
{
    char folder[MOST_PATH];
    const size_t length = strlen(name);
    int first;
    if (length + 2 > sizeof(folder))
        return 0;
    strcat(strcpy(folder, name), "/");
    first = FindFirst(folder);
    return (first < s_FileCount && !CompareNames(s_Files[first].name, folder, length + 1)) || Letters_AreMissing(name);
}

static BuiltPack *FindBuilt(const char *name)
{
    BuiltPack *pack = s_Packs;
    while (pack && CompareNames(pack->name, name, MOST_PATH))
        pack = pack->next;
    return pack;
}

int Mods_HasFile(const char *name)
{
    return FindFile(name) || HasParts(name);
}

int Mods_NeedsPack(const char *name)
{
    return HasParts(name) && !FindBuilt(name);
}

static uint8_t *LoadFile(const ModFile *file, int *size)
{
    PlatformFile *opened;
    uint8_t *data;
    if (file->zipped) {
        data = Zip_Load(file->zip, file->zipped);
        *size = (int)file->zipped->size;
    } else {
        opened = Platform_Open(file->folder, file->path, 0);
        *size = opened ? (int)Platform_GetSize(opened) : 0;
        data = opened ? malloc((size_t)*size + 1) : 0;
        if (data && Platform_ReadAt(opened, 0, data, *size) != *size) {
            free(data);
            data = 0;
        }
        if (opened)
            Platform_Close(opened);
    }
    if (!data)
        Kernel_Log("mods: %s cannot be read", file->path);
    return data;
}

// The game counts with the original size of a picture, so another one would not fit.
static uint8_t *LoadPicture(const ModFile *file, const uint8_t *original, int size, int *newSize)
{
    int width, height, newWidth, newHeight, pngSize;
    uint8_t *png, *texture = 0;
    uint32_t *pixels, *before;
    if (!GameTexture_ReadSize(original, size, &width, &height) || !(png = LoadFile(file, &pngSize)))
        return 0;
    if (!Png_ReadSize(png, pngSize, &newWidth, &newHeight)) {
        Kernel_Log("mods: %s is no PNG picture", file->path);
    } else if (newWidth != width || newHeight != height) {
        Kernel_Log("mods: %s has to stay %d x %d points large", file->path, width, height);
    } else {
        pixels = malloc((size_t)width * height * sizeof(*pixels));
        before = malloc((size_t)width * height * sizeof(*before));
        // Somebody may pack all pictures again after changing one. The others stay as they are.
        if (pixels && before && Png_Decode(png, pngSize, pixels, width * height) && GameTexture_Decode(original, size, before) &&
            memcmp(pixels, before, (size_t)width * height * sizeof(*pixels)))
            texture = GameTexture_Encode(original, size, pixels, newSize);
        free(before);
        free(pixels);
    }
    free(png);
    return texture;
}

static uint8_t *BuildPack(const char *name, const uint8_t *original, int size, int *newSize);

// What the mods have for one file of a pack, or 0 when it stays as it is
static uint8_t *LoadPart(const char *pack, const GamePackFile *file, int *size)
{
    char name[MOST_PATH], picture[MOST_PATH];
    const ModFile *whole, *painted;
    uint8_t *data = 0;
    if (!file->name[0] || strlen(pack) + sizeof(file->name) + 8 > sizeof(name))
        return 0;
    strcat(strcat(strcpy(name, pack), "/"), file->name);
    GamePack_GetPictureName(picture, sizeof(picture), name);
    whole = FindFile(name);
    painted = FindName(picture);
    if (painted && (!whole || painted->order >= whole->order))
        data = LoadPicture(painted, file->data, file->size, size);
    if (!data && whole)
        data = LoadFile(whole, size);
    if (!data && HasParts(name))
        data = BuildPack(name, file->data, file->size, size);
    if (Letters_AreMissing(pack)) {
        int newSize;
        uint8_t *withLetters = Letters_Add(file->name, data ? data : file->data, data ? *size : file->size, &newSize);
        if (withLetters) {
            free(data);
            data = withLetters;
            *size = newSize;
        }
    }
    return data;
}

// Puts a pack together from the original one and what the mods have for it. Returns 0 when nothing changes.
static uint8_t *BuildPack(const char *name, const uint8_t *original, int size, int *newSize)
{
    uint8_t *plain = 0, *built = 0, *packed;
    uint8_t **changed = 0;
    GamePackFile *files = 0;
    GamePack pack;
    int i, changes = 0;
    if (GamePack_IsCompressed(original, size)) {
        plain = GamePack_Decompress(original, size, &size);
        if (!plain)
            return 0;
    }
    if (GamePack_Open(&pack, plain ? plain : original, size)) {
        files = calloc((size_t)pack.count, sizeof(*files));
        changed = calloc((size_t)pack.count, sizeof(*changed));
        for (i = 0; i < pack.count && files && changed; i++) {
            GamePack_Next(&pack, &files[i]);
            changed[i] = LoadPart(name, &files[i], &size);
            if (changed[i]) {
                files[i].data = changed[i];
                files[i].size = size;
                changes++;
            }
        }
        if (changes)
            built = GamePack_Make(files, pack.count, newSize);
        for (i = 0; i < pack.count && changed; i++)
            free(changed[i]);
        free(changed);
        free(files);
    } else {
        Kernel_Log("mods: %s is no pack with names, so single files in it cannot be replaced", name);
    }
    if (built && plain) {
        packed = GamePack_Compress(built, *newSize, newSize);
        free(built);
        built = packed;
    }
    free(plain);
    return built;
}

static void KeepInMemory(const char *name, uint8_t *data, int size)
{
    BuiltPack *pack = data ? calloc(1, sizeof(*pack)) : 0;
    if (!pack) {
        free(data);
        return;
    }
    pack->name = strdup(name);
    pack->data = data;
    pack->size = size;
    pack->next = s_Packs;
    s_Packs = pack;
}

void Mods_BuildPack(const char *name, const uint8_t *original, int size)
{
    int newSize = size;
    uint8_t *data = BuildPack(name, original, size, &newSize);
    if (!data && (data = malloc((size_t)size + 1)) != 0)
        memcpy(data, original, (size_t)size);
    KeepInMemory(name, data, newSize);
}

int Mods_Open(const char *name, PlatformFile **file, const uint8_t **memory, int64_t *size)
{
    BuiltPack *pack = FindBuilt(name);
    const ModFile *found = pack ? 0 : FindFile(name);
    int length;
    if (found && found->zipped) {
        uint8_t *data = LoadFile(found, &length);
        KeepInMemory(name, data, length);
        pack = FindBuilt(name);
        found = 0;
    }
    *file = 0;
    *memory = 0;
    if (pack && pack->data) {
        pack->users++;
        *memory = pack->data;
        *size = pack->size;
        return 1;
    }
    if (found)
        *file = Platform_Open(found->folder, found->path, 0);
    if (*file)
        *size = Platform_GetSize(*file);
    return *file != 0;
}

static void Forget(BuiltPack **link)
{
    BuiltPack *pack = *link;
    *link = pack->next;
    free(pack->name);
    free(pack->data);
    free(pack);
}

// The newest ones stay for a while, because the game often opens a file again. They come first in the list.
static void ForgetOldPacks(void)
{
    BuiltPack **link = &s_Packs;
    int64_t size = 0;
    while (*link) {
        size += (*link)->size;
        if (size > MOST_KEPT && !(*link)->users && link != &s_Packs)
            Forget(link);
        else
            link = &(*link)->next;
    }
}

void Mods_CloseMemory(const uint8_t *memory)
{
    BuiltPack *pack = s_Packs;
    while (pack && pack->data != memory)
        pack = pack->next;
    if (pack)
        pack->users--;
    ForgetOldPacks();
}

int64_t Mods_GetSize(const char *name)
{
    const BuiltPack *pack = FindBuilt(name);
    const ModFile *found = pack ? 0 : FindFile(name);
    PlatformFile *file;
    int64_t size = -1;
    if (pack)
        return pack->size;
    if (found && found->zipped)
        return found->zipped->size;
    file = found ? Platform_Open(found->folder, found->path, 0) : 0;
    if (file) {
        size = Platform_GetSize(file);
        Platform_Close(file);
    }
    return size;
}
