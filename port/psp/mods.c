#include "mods.h"

#include "kernel.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define MOST_MODS 64
#define MOST_PATH 512
#define MOST_DEPTH 8
#define TEXTURES "textures"
#define PACK_NAME 64
#define HAS_NAMES 0x80000000u

// The name is a part of the path, in lower case, as the game's archive does not care about it either.
typedef struct ModFile {
    PlatformFolder folder;
    char *path;
    char *name;
    int order;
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

static uint32_t Read32(const uint8_t *p)
{
    return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24;
}

static void Write32(uint8_t *p, uint32_t value)
{
    p[0] = (uint8_t)value;
    p[1] = (uint8_t)(value >> 8);
    p[2] = (uint8_t)(value >> 16);
    p[3] = (uint8_t)(value >> 24);
}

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

static void TakeEntry(void *argument, const char *name, int isFolder)
{
    Search *search = argument;
    const size_t length = strlen(search->path);
    ModFile *more;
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
        if (s_FileCount == s_FileRoom) {
            more = realloc(s_Files, (s_FileRoom ? s_FileRoom * 2 : 64) * sizeof(*more));
            if (!more)
                return;
            s_FileRoom = s_FileRoom ? s_FileRoom * 2 : 64;
            s_Files = more;
        }
        more = &s_Files[s_FileCount];
        more->path = strdup(search->path);
        more->name = more->path + search->nameAt;
        more->folder = search->folder;
        more->order = search->order;
        s_FileCount += more->path != 0;
    }
    search->path[length] = 0;
}

static void TakeMod(void *argument, const char *name, int isFolder)
{
    (void)argument;
    if (isFolder && name[0] != '.' && CompareNames(name, TEXTURES, MOST_PATH) && s_ModCount < MOST_MODS)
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

void Mods_Start(const char *base)
{
    int i;
    Platform_ListFolder(PLATFORM_FOLDER_MODS, "", TakeMod, 0);
    qsort(s_ModNames, s_ModCount, sizeof(s_ModNames[0]), CompareMods);
    if (base)
        TakeFiles(PLATFORM_FOLDER_DATA, base, -1);
    for (i = 0; i < s_ModCount; i++)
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
    return first < s_FileCount && !CompareNames(s_Files[first].name, folder, length + 1);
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
    return s_FileCount && (FindFile(name) || HasParts(name));
}

int Mods_NeedsPack(const char *name)
{
    return HasParts(name) && !FindBuilt(name);
}

// Packs: the number of files, the size of each, and from the next place that can be divided by 16 on every file behind its name

static int Round16(int size)
{
    return (size + 15) & ~15;
}

static int GetSize(const ModFile *file)
{
    PlatformFile *opened = Platform_Open(file->folder, file->path, 0);
    const int size = opened ? (int)Platform_GetSize(opened) : 0;
    if (opened)
        Platform_Close(opened);
    return size;
}

static void ReadFile(const ModFile *file, uint8_t *to, int size)
{
    PlatformFile *opened = Platform_Open(file->folder, file->path, 0);
    if (!opened)
        return;
    if (Platform_ReadAt(opened, 0, to, size) != size)
        Kernel_Log("mods: %s cannot be read", file->path);
    Platform_Close(opened);
}

// How many files are in the pack, or 0 when it is damaged or has no names.
static int CountFiles(const uint8_t *data, int size)
{
    const uint32_t count = size >= 4 ? Read32(data) & ~HAS_NAMES : 0;
    int64_t end = Round16((int)(count & 0xFFFF) * 4 + 4);
    uint32_t i;
    if (!count || count > 0xFFFF || !(Read32(data) & HAS_NAMES) || end > size)
        return 0;
    for (i = 0; i < count; i++)
        end += PACK_NAME + (int64_t)Read32(data + 4 + i * 4);
    return end <= size ? (int)count : 0;
}

// Some packs are compressed: single bytes, and copies of 3 to 18 bytes from the last 4096. Eight of them share a byte that says which
// is which. A copy names its place in a window that starts at WINDOW_START and holds zeros at first.

#define COMPRESSED_MARK "IECP"
#define COMPRESSED_HEAD 8
#define WINDOW 4096
#define WINDOW_START 0xFEE
#define SHORTEST 3
#define LONGEST 18
#define LARGEST_PACK (64 << 20)

static uint8_t *Decompress(const uint8_t *data, int size, int *outSize)
{
    const uint32_t length = Read32(data + 4);
    uint8_t *out = length <= LARGEST_PACK ? calloc(1, length + 1) : 0;
    uint32_t to = 0;
    int at = COMPRESSED_HEAD;
    int flags = 0;
    if (!out)
        return 0;
    while (at < size && to < length) {
        flags >>= 1;
        if (!(flags & 0x100)) {
            flags = data[at++] | 0xFF00;
            if (at >= size)
                break;
        }
        if (flags & 1) {
            out[to++] = data[at++];
        } else if (at + 1 < size) {
            const int place = data[at] | (data[at + 1] & 0xF0) << 4;
            int count = (data[at + 1] & 15) + SHORTEST;
            const uint32_t back = (to + WINDOW_START - place) & (WINDOW - 1);
            for (; count && to < length; count--, to++)
                out[to] = to >= (back ? back : WINDOW) ? out[to - (back ? back : WINDOW)] : 0;
            at += 2;
        } else {
            break;
        }
    }
    *outSize = (int)length;
    return out;
}

static uint8_t *Compress(const uint8_t *data, int size, int *outSize)
{
    uint8_t *out = malloc((size_t)size + size / 8 + COMPRESSED_HEAD + 2);
    // Where three bytes with this sum were last, plus one
    int *last = calloc(WINDOW, sizeof(*last));
    int at = 0, to = COMPRESSED_HEAD, flagsAt = 0, used = 8;
    if (!out || !last) {
        free(out);
        free(last);
        return 0;
    }
    memcpy(out, COMPRESSED_MARK, 4);
    Write32(out + 4, size);
    while (at < size) {
        int length = 0, from = 0, end;
        if (used == 8) {
            used = 0;
            flagsAt = to++;
            out[flagsAt] = 0;
        }
        if (at + SHORTEST <= size) {
            int *place = &last[(data[at] ^ data[at + 1] << 3 ^ data[at + 2] << 6) & (WINDOW - 1)];
            from = *place - 1;
            if (from >= 0 && at - from < WINDOW)
                while (length < LONGEST && at + length < size && data[from + length] == data[at + length])
                    length++;
        }
        if (length >= SHORTEST) {
            const int place = (from + WINDOW_START) & (WINDOW - 1);
            out[to++] = (uint8_t)place;
            out[to++] = (uint8_t)((place >> 4 & 0xF0) | (length - SHORTEST));
        } else {
            length = 1;
            out[flagsAt] |= 1 << used;
            out[to++] = data[at];
        }
        used++;
        for (end = at + length; at < end; at++)
            if (at + SHORTEST <= size)
                last[(data[at] ^ data[at + 1] << 3 ^ data[at + 2] << 6) & (WINDOW - 1)] = at + 1;
    }
    free(last);
    *outSize = to;
    return out;
}

static void BuildCompressed(const char *name, const uint8_t *original, int size)
{
    int plainSize = 0, packedSize = 0;
    uint8_t *plain = Decompress(original, size, &plainSize);
    uint8_t *packed = 0;
    if (plain)
        Mods_BuildPack(name, plain, plainSize);
    free(plain);
    if (plain && s_Packs && s_Packs->data && !CompareNames(s_Packs->name, name, MOST_PATH)) {
        packed = Compress(s_Packs->data, s_Packs->size, &packedSize);
        if (packed) {
            free(s_Packs->data);
            s_Packs->data = packed;
            s_Packs->size = packedSize;
        }
    }
}

void Mods_BuildPack(const char *name, const uint8_t *original, int size)
{
    const int count = CountFiles(original, size);
    BuiltPack *pack = calloc(1, sizeof(*pack));
    const uint8_t *from;
    uint8_t *to;
    int pass, i;
    if (size > COMPRESSED_HEAD && !memcmp(original, COMPRESSED_MARK, 4)) {
        free(pack);
        BuildCompressed(name, original, size);
        return;
    }
    if (!pack)
        return;
    pack->name = strdup(name);
    if (!count)
        Kernel_Log("mods: %s is no pack with names, so single files in it cannot be replaced", name);
    // First only to learn how large it gets
    for (pass = 0; pass < 2 && count; pass++) {
        const int head = Round16(count * 4 + 4);
        int at = head;
        if (pass) {
            pack->data = calloc(1, pack->size);
            if (!pack->data)
                break;
            Write32(pack->data, count | HAS_NAMES);
        }
        from = original + head;
        for (i = 0; i < count; i++) {
            const int oldSize = (int)Read32(original + 4 + i * 4);
            const ModFile *file = FindPart(name, (const char *)from);
            const int length = file ? GetSize(file) : oldSize;
            const int newSize = file ? Round16(length) : oldSize;
            if (pass) {
                to = pack->data + at;
                Write32(pack->data + 4 + i * 4, newSize);
                memcpy(to, from, PACK_NAME);
                if (file)
                    ReadFile(file, to + PACK_NAME, length);
                else
                    memcpy(to + PACK_NAME, from + PACK_NAME, oldSize);
            }
            at += PACK_NAME + newSize;
            from += PACK_NAME + oldSize;
        }
        pack->size = at;
    }
    if (!pack->data) {
        pack->size = size;
        pack->data = malloc(size);
        if (pack->data)
            memcpy(pack->data, original, size);
    }
    pack->next = s_Packs;
    s_Packs = pack;
}

int Mods_Open(const char *name, PlatformFile **file, const uint8_t **memory, int64_t *size)
{
    BuiltPack *pack = FindBuilt(name);
    const ModFile *found = pack ? 0 : FindFile(name);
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

void Mods_CloseMemory(const uint8_t *memory)
{
    BuiltPack **link = &s_Packs;
    BuiltPack *pack;
    while (*link && (*link)->data != memory)
        link = &(*link)->next;
    pack = *link;
    if (!pack || --pack->users > 0)
        return;
    *link = pack->next;
    free(pack->name);
    free(pack->data);
    free(pack);
}
