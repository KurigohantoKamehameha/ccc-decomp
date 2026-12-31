#include "pack.h"

#include "../codec/inflate.h"
#include "../codec/picture.h"
#include "../codec/png.h"
#include "../platform/platform.h"
#include "hash.h"
#include "kernel.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LIST_NAME "textures.ini"
#define KEY_DIGITS 24
#define MAX_PATH 512
#define MAX_PICTURE (64 << 20)
#define TEXTURE_SEED 0xBACD7814u
#define PALETTE_SEED 0xC0108888u
#define ZIP_DEFLATED 8
#define MAX_WORKERS 8
#define MAX_WAITING 1024
#define WORKER_STACK (1 << 20)

// Where a file lies in the ZIP file. The names themselves are not kept, there can be more than a hundred thousand.
typedef struct Entry {
    uint64_t name;
    uint32_t offset;
    uint32_t size;
    // How many bytes it takes in the ZIP file when it is compressed there, otherwise 0
    uint32_t packedSize;
} Entry;

// A picture of the list: address, palette and contents of the texture, then where its path stands in the list.
typedef struct Picture {
    uint32_t address, palette, contents;
    uint32_t path;
} Picture;

struct PackPicture {
    uint8_t *file;
    int size;
    uint32_t *pixels;
    int count;
    // Which worker has it, and the how manyth it is there
    struct Worker *worker;
    uint32_t number;
};

// A thread that decodes pictures in the order it gets them. Only the main thread touches the counts.
typedef struct Worker {
    PackPicture *waiting[MAX_WAITING];
    PlatformSignal *start, *done;
    uint32_t given, finished;
} Worker;

// Where the list is: in a folder of the computer or of the ZIP file, with a slash at the end if it is not empty
static PlatformFolder s_Root;
static char s_Folder[MAX_PATH];
static PlatformFile *s_Zip;
static PlatformFile *s_ListFile;
static uint32_t s_ListAt;
// The whole list, if it is compressed in the ZIP file
static char *s_PackedList;
static Entry *s_Entries;
static int s_EntryCount;
static Picture *s_Pictures;
static int s_PictureCount;
static int s_IsHash32, s_IgnoresAddress;
static int s_IsOpen;
static int s_HasList;
static Worker s_Workers[MAX_WORKERS];
static int s_WorkerCount;

static uint32_t Read16(const uint8_t *p)
{
    return p[0] | p[1] << 8;
}

static uint32_t Read32(const uint8_t *p)
{
    return Read16(p) | Read16(p + 2) << 16;
}

static uint64_t Read64(const uint8_t *p)
{
    return Read32(p) | (uint64_t)Read32(p + 4) << 32;
}

// Files

static int CompareEntries(const void *a, const void *b)
{
    const uint64_t x = ((const Entry *)a)->name;
    const uint64_t y = ((const Entry *)b)->name;
    return x < y ? -1 : x > y;
}

static const Entry *FindEntry(const char *name)
{
    Entry wanted;
    wanted.name = Hash_Make64(name, strlen(name), 0);
    return bsearch(&wanted, s_Entries, s_EntryCount, sizeof(Entry), CompareEntries);
}

static uint8_t *ReadPart(PlatformFile *file, int64_t offset, int size)
{
    uint8_t *data = malloc(size + 1);
    if (data && Platform_ReadAt(file, offset, data, size) != size) {
        free(data);
        return 0;
    }
    if (data)
        data[size] = 0;
    return data;
}

// The end of a ZIP file says where its table of contents is. Those with more than 65535 files have a second, larger end.
static int FindContents(int64_t *offset, int64_t *size, int *count)
{
    const int64_t whole = Platform_GetSize(s_Zip);
    const int length = whole < 65557 ? (int)whole : 65557;
    uint8_t *tail = length < 22 ? 0 : ReadPart(s_Zip, whole - length, length);
    int i, isFound = 0;
    if (!tail)
        return 0;
    for (i = length - 22; i >= 0 && !isFound; i--) {
        if (Read32(tail + i) != 0x06054B50)
            continue;
        isFound = 1;
        *count = Read16(tail + i + 10);
        *size = Read32(tail + i + 12);
        *offset = Read32(tail + i + 16);
        if (i >= 20 && Read32(tail + i - 20) == 0x07064B50) {
            uint8_t *large = ReadPart(s_Zip, (int64_t)Read64(tail + i - 12), 56);
            isFound = large && Read32(large) == 0x06064B50;
            if (isFound) {
                *count = (int)Read64(large + 32);
                *size = (int64_t)Read64(large + 40);
                *offset = (int64_t)Read64(large + 48);
            }
            free(large);
        }
    }
    free(tail);
    return isFound;
}

// The list may lie in a folder inside of the ZIP file.
static void KeepShortestFolder(const char *name, int size)
{
    const int length = size - (int)strlen(LIST_NAME);
    if (length < 0 || length >= MAX_PATH || memcmp(name + length, LIST_NAME, strlen(LIST_NAME)) || (length && name[length - 1] != '/'))
        return;
    if (s_HasList && length >= (int)strlen(s_Folder))
        return;
    memcpy(s_Folder, name, length);
    s_Folder[length] = 0;
    s_HasList = 1;
}

static int ReadContents(void)
{
    int64_t offset, size;
    int count, i;
    uint8_t *table;
    const uint8_t *p;
    if (!FindContents(&offset, &size, &count) || count <= 0 || size <= 0 || size > MAX_PICTURE * 4LL || count > size / 46)
        return 0;
    table = ReadPart(s_Zip, offset, (int)size);
    s_Entries = malloc(count * sizeof(Entry));
    if (!table || !s_Entries) {
        free(table);
        return 0;
    }
    for (i = 0, p = table; i < count && p + 46 <= table + size && Read32(p) == 0x02014B50; i++) {
        const int nameSize = Read16(p + 28);
        const uint32_t at = Read32(p + 42);
        if (p + 46 + nameSize > table + size)
            break;
        KeepShortestFolder((const char *)p + 46, nameSize);
        // ZIP files that are larger than 4 GB have to be unpacked.
        if ((Read16(p + 10) == 0 || Read16(p + 10) == ZIP_DEFLATED) && at != 0xFFFFFFFF) {
            Entry *entry = &s_Entries[s_EntryCount++];
            entry->name = Hash_Make64(p + 46, nameSize, 0);
            entry->offset = at;
            entry->size = Read32(p + 24);
            entry->packedSize = Read16(p + 10) ? Read32(p + 20) : 0;
        }
        p += 46 + nameSize + Read16(p + 30) + Read16(p + 32);
    }
    free(table);
    qsort(s_Entries, s_EntryCount, sizeof(Entry), CompareEntries);
    return s_EntryCount > 0 && s_HasList;
}

// Returns the file or where it lies in the ZIP file. What is no part of the ZIP file has to be closed.
static PlatformFile *OpenPart(const char *path, int64_t *offset, int64_t *size, int *packedSize)
{
    char full[MAX_PATH * 2];
    PlatformFile *file;
    const Entry *entry;
    uint8_t head[30];
    snprintf(full, sizeof(full), "%s%s", s_Folder, path);
    *packedSize = 0;
    if (!s_Zip) {
        file = Platform_Open(s_Root, full, 0);
        *offset = 0;
        *size = file ? Platform_GetSize(file) : 0;
        return file;
    }
    entry = FindEntry(full);
    if (!entry || Platform_ReadAt(s_Zip, entry->offset, head, sizeof(head)) != (int)sizeof(head) || Read32(head) != 0x04034B50)
        return 0;
    *offset = (int64_t)entry->offset + sizeof(head) + Read16(head + 26) + Read16(head + 28);
    *size = entry->size;
    *packedSize = (int)entry->packedSize;
    return s_Zip;
}

static uint8_t *ReadPacked(PlatformFile *file, int64_t offset, int packedSize, int size)
{
    uint8_t *packed = packedSize > 0 && packedSize <= MAX_PICTURE ? ReadPart(file, offset, packedSize) : 0;
    uint8_t *data = packed ? malloc(size + 1) : 0;
    if (data && Inflate(packed, packedSize, data, size) != size) {
        free(data);
        data = 0;
    }
    if (data)
        data[size] = 0;
    free(packed);
    return data;
}

static uint8_t *ReadFile(const char *path, int *size)
{
    int64_t offset, length;
    int packedSize;
    PlatformFile *file = OpenPart(path, &offset, &length, &packedSize);
    uint8_t *data = 0;
    if (!file)
        return 0;
    if (length > 0 && length <= MAX_PICTURE)
        data = packedSize ? ReadPacked(file, offset, packedSize, (int)length) : ReadPart(file, offset, (int)length);
    *size = (int)length;
    if (file != s_Zip)
        Platform_Close(file);
    return data;
}

// The list

static int ComparePictures(const void *a, const void *b)
{
    const Picture *x = a;
    const Picture *y = b;
    if (x->contents != y->contents)
        return x->contents < y->contents ? -1 : 1;
    if (x->palette != y->palette)
        return x->palette < y->palette ? -1 : 1;
    if (x->address != y->address)
        return x->address < y->address ? -1 : 1;
    return 0;
}

static int GetDigit(char c)
{
    return c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : c >= 'A' && c <= 'F' ? c - 'A' + 10 : -1;
}

// 24 digits, a sign and a path. Pictures for smaller levels have more digits and are not used.
static int ReadPicture(const char *line, const char *list, Picture *picture)
{
    uint32_t numbers[3] = {0, 0, 0};
    int i;
    for (i = 0; i < KEY_DIGITS; i++) {
        const int digit = GetDigit(line[i]);
        if (digit < 0)
            return 0;
        numbers[i / 8] = numbers[i / 8] << 4 | digit;
    }
    line += KEY_DIGITS;
    line += strspn(line, " \t");
    if (*line++ != '=')
        return 0;
    line += strspn(line, " \t");
    if (*line == '\r' || *line == '\n' || !*line)
        return 0;
    picture->address = numbers[0];
    picture->palette = numbers[1];
    picture->contents = numbers[2];
    picture->path = (uint32_t)(line - list);
    return 1;
}

static int HasValue(const char *line, const char *name, const char *value)
{
    const size_t length = strlen(name);
    if (strncmp(line, name, length))
        return 0;
    line += length + strspn(line + length, " \t");
    if (*line != '=')
        return 0;
    line += 1 + strspn(line + 1, " \t");
    return !strncmp(line, value, strlen(value));
}

static int ReadList(void)
{
    int size, room = 0;
    char *list = (char *)ReadFile(LIST_NAME, &size);
    char *line = list;
    int hasHash = 0;
    while (line && *line) {
        char *end = line + strcspn(line, "\n");
        if (s_PictureCount == room) {
            Picture *more = realloc(s_Pictures, (room = room ? room * 2 : 4096) * sizeof(Picture));
            if (!more)
                break;
            s_Pictures = more;
        }
        if (ReadPicture(line, list, &s_Pictures[s_PictureCount]))
            s_PictureCount++;
        else if (HasValue(line, "hash", "xxh32"))
            hasHash = s_IsHash32 = 1;
        else if (HasValue(line, "hash", "xxh64"))
            hasHash = 1;
        else if (HasValue(line, "ignoreAddress", "true"))
            s_IgnoresAddress = 1;
        line = *end ? end + 1 : end;
    }
    free(list);
    if (s_PictureCount && !hasHash)
        Platform_Log("texture pack: its way of naming pictures is not known");
    if (s_PictureCount)
        qsort(s_Pictures, s_PictureCount, sizeof(Picture), ComparePictures);
    return s_PictureCount && hasHash;
}

// Decoding

static void DecodePicture(PackPicture *picture)
{
    if (!Png_Decode(picture->file, picture->size, picture->pixels, picture->count) &&
        !Picture_Decode(picture->file, picture->size, picture->pixels, picture->count))
        memset(picture->pixels, 0, (size_t)picture->count * 4);
}

static void RunWorker(void *argument)
{
    Worker *worker = argument;
    uint32_t i;
    for (i = 0;; i++) {
        Platform_WaitSignal(worker->start);
        DecodePicture(worker->waiting[i % MAX_WAITING]);
        Platform_RaiseSignal(worker->done);
    }
}

static void StartWorkers(void)
{
    const int count = Platform_GetCoreCount() - 1;
    while (s_WorkerCount < count && s_WorkerCount < MAX_WORKERS) {
        Worker *worker = &s_Workers[s_WorkerCount];
        worker->start = Platform_NewSignal();
        worker->done = Platform_NewSignal();
        if (!Platform_StartThread(RunWorker, worker, WORKER_STACK))
            break;
        s_WorkerCount++;
    }
}

// A worker finishes its pictures in the order they were given.
static void WaitUntil(Worker *worker, uint32_t number)
{
    while ((int32_t)(worker->finished - number) <= 0) {
        Platform_WaitSignal(worker->done);
        worker->finished++;
    }
}

static void StartDecoding(PackPicture *picture)
{
    static int next;
    Worker *worker;
    if (!s_WorkerCount) {
        DecodePicture(picture);
        return;
    }
    next = (next + 1) % s_WorkerCount;
    worker = &s_Workers[next];
    if (worker->given - worker->finished == MAX_WAITING)
        WaitUntil(worker, worker->finished);
    picture->worker = worker;
    picture->number = worker->given;
    worker->waiting[worker->given++ % MAX_WAITING] = picture;
    Platform_RaiseSignal(worker->start);
}

uint32_t *Pack_Finish(PackPicture *picture)
{
    uint32_t *pixels = picture->pixels;
    if (picture->worker)
        WaitUntil(picture->worker, picture->number);
    free(picture->file);
    free(picture);
    return pixels;
}

static int IsZip(const char *path)
{
    const char *end = path + strlen(path);
    return end - path >= 4 && end[-4] == '.' && tolower((unsigned char)end[-3]) == 'z' && tolower((unsigned char)end[-2]) == 'i' &&
           tolower((unsigned char)end[-1]) == 'p';
}

static int OpenPlace(PlatformFolder root, const char *path)
{
    const size_t length = strlen(path);
    s_Root = root;
    if (length + 1 >= sizeof(s_Folder))
        return 0;
    if (!IsZip(path)) {
        snprintf(s_Folder, sizeof(s_Folder), "%s/", path);
        return 1;
    }
    s_Zip = Platform_Open(root, path, 0);
    return s_Zip && ReadContents();
}

int Pack_Check(const char *path)
{
    const int isGood = IsZip(path) && OpenPlace(PLATFORM_FOLDER_NONE, path);
    if (s_Zip)
        Platform_Close(s_Zip);
    free(s_Entries);
    s_Zip = 0;
    s_Entries = 0;
    s_EntryCount = s_HasList = 0;
    s_Folder[0] = 0;
    return isGood;
}

int Pack_Open(const char *path)
{
    int64_t at, size;
    int packedSize;
    char text[128];
    if (path ? !OpenPlace(PLATFORM_FOLDER_NONE, path) : !OpenPlace(PLATFORM_FOLDER_MODS, PACK_FILE)) {
        if (path || s_Zip) {
            Platform_Log("texture pack: the ZIP file cannot be read or has no " LIST_NAME);
            return 0;
        }
        OpenPlace(PLATFORM_FOLDER_MODS, "textures");
    }
    if (!ReadList()) {
        s_PictureCount = 0;
        return 0;
    }
    s_ListFile = OpenPart(LIST_NAME, &at, &size, &packedSize);
    s_ListAt = (uint32_t)at;
    if (packedSize)
        s_PackedList = (char *)ReadFile(LIST_NAME, &packedSize);
    snprintf(text, sizeof(text), "texture pack: %d pictures", s_PictureCount);
    Platform_Log(text);
    if (!Picture_Start())
        Platform_Log("texture pack: this program was built without the decoder for KTX2 pictures");
    StartWorkers();
    s_IsOpen = 1;
    return 1;
}

int Pack_IsOpen(void)
{
    return s_IsOpen;
}

// Finding

static uint32_t MakeHash(const uint8_t *data, size_t size)
{
    return s_IsHash32 ? Hash_Make32(data, size, TEXTURE_SEED) : (uint32_t)Hash_Make64(data, size, TEXTURE_SEED);
}

// The same numbers PPSSPP works out, because the names of the pictures are made of them.
static uint32_t MarkContents(const Level *level)
{
    static const int bits[11] = {16, 16, 16, 32, 4, 8, 16, 32, 4, 8, 8};
    const int format = Ge_Bits(GE_TEXTURE_FORMAT, 0, 4);
    const int depth = bits[format < 11 ? format : 10];
    const int stride = Ge_Bits(GE_TEXTURE_STRIDE, 0, 11);
    const int width = level->width;
    uint32_t hash = 0;
    int y;
    if (stride <= width)
        return MakeHash(level->pixels, (size_t)depth * (stride * level->height + width - stride) / 8);
    for (y = 0; y < level->height; y++)
        hash = hash * 11 ^ MakeHash(level->pixels + (size_t)y * stride * depth / 8, depth * width / 8);
    return hash;
}

static uint32_t MarkPalette(void)
{
    const uint32_t size = Ge_Bits(GE_TEXTURE_SIZE, 0, 16) & 0xF0F;
    const int base = Ge_Bits(GE_PALETTE_FORMAT, 16, 5) * (Ge_Bits(GE_PALETTE_FORMAT, 0, 2) == GE_FORMAT_8888 ? 4 : 2) * 16;
    int length = Texture_GetPaletteSize() + base;
    if (!Texture_UsesPalette())
        return size;
    if (length > (int)sizeof(g_Ge.palette))
        length = sizeof(g_Ge.palette);
    return size ^ Hash_Make32(g_Ge.palette, length, PALETTE_SEED) ^ g_Ge.regs[GE_PALETTE_FORMAT];
}

static const Picture *FindPicture(uint32_t address, uint32_t palette, uint32_t contents)
{
    const Picture wanted = {address, palette, contents, 0};
    return bsearch(&wanted, s_Pictures, s_PictureCount, sizeof(Picture), ComparePictures);
}

// Letters are white with 16 steps of alpha. Packs made with another version of the game know them under another palette.
static int IsLetterPalette(void)
{
    int i;
    if (Ge_Bits(GE_TEXTURE_FORMAT, 0, 4) != 4 || Ge_Bits(GE_PALETTE_FORMAT, 0, 2) != GE_FORMAT_4444)
        return 0;
    for (i = 0; i < 16; i++) {
        if (Read16(g_Ge.palette + i * 2) != (uint32_t)(i << 12 | 0xFFF))
            return 0;
    }
    return 1;
}

// The picture for these contents, when there is only one.
static const Picture *FindOnly(uint32_t contents)
{
    int low = 0;
    int high = s_PictureCount;
    while (low < high) {
        const int middle = (low + high) / 2;
        if (s_Pictures[middle].contents < contents)
            low = middle + 1;
        else
            high = middle;
    }
    if (low == s_PictureCount || s_Pictures[low].contents != contents)
        return 0;
    return low + 1 < s_PictureCount && s_Pictures[low + 1].contents == contents ? 0 : &s_Pictures[low];
}

static PackPicture *StartPicture(const Picture *picture, int *width, int *height)
{
    char path[MAX_PATH];
    PackPicture *result;
    uint8_t *data;
    int size;
    if (s_PackedList)
        size = snprintf(path, sizeof(path), "%.*s", (int)strcspn(s_PackedList + picture->path, "\r\n"), s_PackedList + picture->path);
    else
        size = Platform_ReadAt(s_ListFile, (int64_t)s_ListAt + picture->path, path, sizeof(path) - 1);
    if (size <= 0)
        return 0;
    path[size < (int)sizeof(path) ? size : (int)sizeof(path) - 1] = 0;
    path[strcspn(path, "#\r\n")] = 0;
    for (size = (int)strlen(path); size && (path[size - 1] == ' ' || path[size - 1] == '\t'); size--)
        path[size - 1] = 0;
    data = ReadFile(path, &size);
    if (!data)
        return 0;
    result = calloc(1, sizeof(*result));
    if (result && (Png_ReadSize(data, size, width, height) || Picture_ReadSize(data, size, width, height))) {
        result->file = data;
        result->size = size;
        result->count = *width * *height;
        result->pixels = malloc((size_t)result->count * 4);
        if (result->pixels) {
            StartDecoding(result);
            return result;
        }
    }
    free(result);
    free(data);
    return 0;
}

PackPicture *Pack_Find(const Level *level, int *width, int *height)
{
    const uint32_t contents = MarkContents(level);
    const uint32_t palette = MarkPalette();
    const Picture *picture = 0;
    if (!s_IgnoresAddress)
        picture = FindPicture(Address_Of(level->pixels) & 0x3FFFFFFF, palette, contents);
    if (!picture)
        picture = FindPicture(0, palette, contents);
    if (!picture)
        picture = FindPicture(0, 0, contents);
    if (!picture && IsLetterPalette())
        picture = FindOnly(contents);
    return picture ? StartPicture(picture, width, height) : 0;
}
