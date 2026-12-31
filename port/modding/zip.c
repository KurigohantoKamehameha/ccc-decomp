#include "zip.h"

#include "../codec/deflate.h"
#include "../codec/inflate.h"

#include <stdlib.h>
#include <string.h>

#define LOCAL_MARK 0x04034B50u
#define LIST_MARK 0x02014B50u
#define END_MARK 0x06054B50u
#define LOCAL_HEAD 30
#define LIST_HEAD 46
#define END_HEAD 22
#define LONGEST_COMMENT 65535
#define VERSION 20
#define NAMES_ARE_UTF8 0x800
#define METHOD_PACKED 8
// 1 January 1980, the first day the format knows
#define NO_DATE 0x21
#define LARGEST_LIST (64 << 20)
#define LARGEST_ENTRY (256 << 20)
#define LARGEST_FILE 0xFFFFFFFFll
#define MOST_FILES 65535

static uint32_t Read16(const uint8_t *p)
{
    return p[0] | (uint32_t)p[1] << 8;
}

static uint32_t Read32(const uint8_t *p)
{
    return Read16(p) | Read16(p + 2) << 16;
}

static uint8_t *Put16(uint8_t *p, uint32_t value)
{
    p[0] = (uint8_t)value;
    p[1] = (uint8_t)(value >> 8);
    return p + 2;
}

static uint8_t *Put32(uint8_t *p, uint32_t value)
{
    return Put16(Put16(p, value), value >> 16);
}

// The end of the file says where the list is. A comment can stand behind it.
static int FindList(PlatformFile *file, uint32_t *offset, uint32_t *size, int *count)
{
    const int64_t whole = Platform_GetSize(file);
    const int length = whole < END_HEAD + LONGEST_COMMENT ? (int)whole : END_HEAD + LONGEST_COMMENT;
    uint8_t *end = length >= END_HEAD ? malloc((size_t)length) : 0;
    int at = length - END_HEAD;
    int isFound;
    if (!end || Platform_ReadAt(file, whole - length, end, length) != length)
        at = -1;
    while (at >= 0 && Read32(end + at) != END_MARK)
        at--;
    isFound = at >= 0;
    if (isFound) {
        *count = (int)Read16(end + at + 10);
        *size = Read32(end + at + 12);
        *offset = Read32(end + at + 16);
        isFound = *size <= LARGEST_LIST && (int64_t)*offset + *size <= whole;
    }
    free(end);
    return isFound;
}

int Zip_Open(Zip *zip, PlatformFile *file)
{
    uint32_t offset, size, at = 0;
    int count, i;
    uint8_t *list;
    memset(zip, 0, sizeof(*zip));
    if (!FindList(file, &offset, &size, &count))
        return 0;
    list = malloc((size_t)size + 1);
    zip->entries = calloc((size_t)count + 1, sizeof(*zip->entries));
    if (!list || !zip->entries || Platform_ReadAt(file, offset, list, (int)size) != (int)size) {
        free(list);
        free(zip->entries);
        return 0;
    }
    for (i = 0; i < count && at + LIST_HEAD <= size && Read32(list + at) == LIST_MARK; i++) {
        const uint8_t *head = list + at;
        const uint32_t length = Read16(head + 28);
        const uint32_t method = Read16(head + 10);
        ZipEntry *entry = &zip->entries[zip->count];
        if (at + LIST_HEAD + length > size)
            break;
        at += LIST_HEAD + length + Read16(head + 30) + Read16(head + 32);
        entry->packedSize = Read32(head + 20);
        entry->size = Read32(head + 24);
        entry->offset = Read32(head + 42);
        entry->isPacked = method == METHOD_PACKED;
        // Encrypted files and rare methods are left out, and folders too.
        if (Read16(head + 8) & 1 || (method && method != METHOD_PACKED) || !length || head[LIST_HEAD + length - 1] == '/' ||
            entry->size > LARGEST_ENTRY || entry->packedSize > LARGEST_ENTRY || (!method && entry->size != entry->packedSize))
            continue;
        entry->name = malloc((size_t)length + 1);
        if (!entry->name)
            continue;
        memcpy(entry->name, head + LIST_HEAD, length);
        entry->name[length] = 0;
        zip->count++;
    }
    free(list);
    zip->file = file;
    return 1;
}

void Zip_Close(Zip *zip)
{
    int i;
    for (i = 0; i < zip->count; i++)
        free(zip->entries[i].name);
    free(zip->entries);
    if (zip->file)
        Platform_Close(zip->file);
    memset(zip, 0, sizeof(*zip));
}

uint8_t *Zip_Load(const Zip *zip, const ZipEntry *entry)
{
    uint8_t head[LOCAL_HEAD];
    uint8_t *packed, *data;
    int isGood;
    if (Platform_ReadAt(zip->file, entry->offset, head, sizeof(head)) != sizeof(head) || Read32(head) != LOCAL_MARK)
        return 0;
    packed = malloc((size_t)entry->packedSize + 1);
    data = entry->isPacked ? malloc((size_t)entry->size + 1) : packed;
    isGood = packed && data &&
             Platform_ReadAt(zip->file, (int64_t)entry->offset + LOCAL_HEAD + Read16(head + 26) + Read16(head + 28), packed,
                 (int)entry->packedSize) == (int)entry->packedSize;
    if (isGood && entry->isPacked)
        isGood = Inflate(packed, (int)entry->packedSize, data, (int)entry->size) == (int)entry->size;
    if (entry->isPacked)
        free(packed);
    if (!isGood) {
        free(data);
        data = 0;
    }
    return data;
}

void ZipWriter_Start(ZipWriter *writer, PlatformFile *file)
{
    memset(writer, 0, sizeof(*writer));
    writer->file = file;
    writer->hasFailed = !file;
}

static int Write(ZipWriter *writer, const uint8_t *data, int size)
{
    writer->hasFailed |= size && Platform_Write(writer->file, data, size) != size;
    writer->size += size;
    return !writer->hasFailed;
}

// What the heads in front of the file and in the list have in common
static uint8_t *PutHead(uint8_t *to, int isPacked, uint32_t sum, int packedSize, int size, int nameLength)
{
    to = Put16(to, VERSION);
    to = Put16(to, NAMES_ARE_UTF8);
    to = Put16(to, isPacked ? METHOD_PACKED : 0);
    to = Put32(to, (uint32_t)NO_DATE << 16);
    to = Put32(to, sum);
    to = Put32(to, (uint32_t)packedSize);
    to = Put32(to, (uint32_t)size);
    to = Put16(to, (uint32_t)nameLength);
    return Put16(to, 0);
}

int ZipWriter_Add(ZipWriter *writer, const char *name, const uint8_t *data, int size, int isPacked)
{
    const int length = (int)strlen(name);
    const uint32_t sum = Deflate_Checksum(0, data, size);
    uint8_t *packed = isPacked ? malloc((size_t)Deflate_GetRoom(size)) : 0;
    int packedSize = packed ? Deflate(data, size, packed) : -1;
    uint8_t head[LIST_HEAD];
    uint8_t *to;
    // A file that does not get smaller is stored as it is.
    isPacked = packedSize >= 0 && packedSize < size;
    packedSize = isPacked ? packedSize : size;
    if (writer->count == MOST_FILES || writer->size + packedSize + writer->listSize + (LOCAL_HEAD + LIST_HEAD + length) * 2ll > LARGEST_FILE)
        writer->hasFailed = 1;
    if (writer->listSize + LIST_HEAD + length > writer->listRoom) {
        const int room = (writer->listRoom + LIST_HEAD + length) * 2;
        uint8_t *more = realloc(writer->list, (size_t)room);
        writer->hasFailed |= !more;
        writer->list = more ? more : writer->list;
        writer->listRoom = more ? room : writer->listRoom;
    }
    if (!writer->hasFailed) {
        const uint32_t offset = (uint32_t)writer->size;
        PutHead(Put32(head, LOCAL_MARK), isPacked, sum, packedSize, size, length);
        Write(writer, head, LOCAL_HEAD);
        Write(writer, (const uint8_t *)name, length);
        Write(writer, isPacked ? packed : data, packedSize);
        memset(head, 0, sizeof(head));
        to = Put16(Put32(head, LIST_MARK), VERSION);
        PutHead(to, isPacked, sum, packedSize, size, length);
        Put32(head + 42, offset);
        memcpy(writer->list + writer->listSize, head, LIST_HEAD);
        memcpy(writer->list + writer->listSize + LIST_HEAD, name, (size_t)length);
        writer->listSize += LIST_HEAD + length;
        writer->count++;
    }
    free(packed);
    return !writer->hasFailed;
}

int ZipWriter_Finish(ZipWriter *writer)
{
    uint8_t end[END_HEAD] = {0};
    const uint32_t offset = (uint32_t)writer->size;
    if (!writer->hasFailed) {
        Write(writer, writer->list, writer->listSize);
        Put32(end, END_MARK);
        Put16(end + 8, (uint32_t)writer->count);
        Put16(end + 10, (uint32_t)writer->count);
        Put32(end + 12, (uint32_t)writer->listSize);
        Put32(end + 16, offset);
        Write(writer, end, END_HEAD);
    }
    if (writer->file)
        writer->hasFailed |= !Platform_Close(writer->file);
    free(writer->list);
    writer->list = 0;
    writer->file = 0;
    return !writer->hasFailed;
}
