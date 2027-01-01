#include "archive.h"

#include <stdlib.h>
#include <string.h>

#define CHUNK_HEAD 16
#define TABLE_HEAD 8
#define FIRST_COLUMN 32
#define LARGEST_TABLE (64 << 20)
#define LARGEST_FILE (256 << 20)
#define COMPRESSED_MARK "CRILAYLA"
#define COMPRESSED_HEAD 16
// So many bytes at the start of a compressed file are stored as they are.
#define PLAIN_START 256

typedef enum Storage { STORAGE_CONSTANT = 3, STORAGE_ROW = 5 } Storage;
typedef enum Kind { KIND_TEXT = 10, KIND_DATA = 11 } Kind;

// A table of CRI. All places are counted from the start of the data.
typedef struct Table {
    uint8_t *data;
    uint32_t size;
    uint32_t rows, texts;
    int columnCount, rowSize, rowCount;
} Table;

typedef struct Column {
    int kind;
    int isInRow;
    // From the start of the row, or of the data when the value is the same for all rows
    uint32_t at;
} Column;

static uint32_t Read16(const uint8_t *p)
{
    return (uint32_t)p[0] << 8 | p[1];
}

static uint32_t Read32(const uint8_t *p)
{
    return Read16(p) << 16 | Read16(p + 2);
}

static uint32_t ReadLow32(const uint8_t *p)
{
    return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24;
}

static uint32_t GetWidth(int kind)
{
    static const uint8_t widths[] = {1, 1, 2, 2, 4, 4, 8, 8, 4, 8, 4, 8};
    return kind < (int)sizeof(widths) ? widths[kind] : 0;
}

static const char *GetText(const Table *table, uint32_t offset)
{
    const uint32_t at = table->texts + offset;
    if (at < table->texts || at >= table->size || !memchr(table->data + at, 0, table->size - at))
        return "";
    return (const char *)table->data + at;
}

static int LoadTable(Table *table, const Archive *archive, int64_t offset)
{
    uint8_t head[CHUNK_HEAD];
    uint32_t key = 0x655F;
    uint32_t i;
    memset(table, 0, sizeof(*table));
    if (archive->read(archive->source, offset, head, CHUNK_HEAD) != CHUNK_HEAD)
        return 0;
    table->size = ReadLow32(head + 8);
    if (table->size < FIRST_COLUMN || table->size > LARGEST_TABLE)
        return 0;
    table->data = malloc(table->size);
    if (!table->data || archive->read(archive->source, offset + CHUNK_HEAD, table->data, (int)table->size) != (int)table->size)
        return 0;
    // Some are hidden behind a simple series of numbers.
    if (memcmp(table->data, "@UTF", 4)) {
        for (i = 0; i < table->size; i++, key *= 0x4115)
            table->data[i] ^= (uint8_t)key;
    }
    if (memcmp(table->data, "@UTF", 4))
        return 0;
    table->rows = TABLE_HEAD + Read32(table->data + 8);
    table->texts = TABLE_HEAD + Read32(table->data + 12);
    table->columnCount = (int)Read16(table->data + 24);
    table->rowSize = (int)Read16(table->data + 26);
    table->rowCount = (int)Read32(table->data + 28);
    return table->rows <= table->size && table->texts <= table->size && table->rowCount >= 0 &&
           (uint64_t)table->rowSize * (uint32_t)table->rowCount <= table->size - table->rows;
}

static int FindColumn(const Table *table, const char *name, Column *column)
{
    uint32_t at = FIRST_COLUMN;
    uint32_t inRow = 0;
    int i;
    for (i = 0; i < table->columnCount && at + 5 <= table->size; i++) {
        const int storage = table->data[at] >> 4;
        const int isFound = !strcmp(GetText(table, Read32(table->data + at + 1)), name);
        column->kind = table->data[at] & 15;
        column->isInRow = storage == STORAGE_ROW;
        at += 5;
        column->at = column->isInRow ? inRow : at;
        if (isFound)
            return (column->isInRow || storage == STORAGE_CONSTANT) &&
                   column->at + GetWidth(column->kind) <= (column->isInRow ? (uint32_t)table->rowSize : table->size);
        if (column->isInRow)
            inRow += GetWidth(column->kind);
        else if (storage == STORAGE_CONSTANT)
            at += GetWidth(column->kind);
    }
    return 0;
}

static const uint8_t *GetCell(const Table *table, const Column *column, int row)
{
    return table->data + column->at + (column->isInRow ? table->rows + (uint32_t)row * (uint32_t)table->rowSize : 0);
}

static int64_t GetNumber(const Table *table, const Column *column, int row)
{
    const uint8_t *cell = GetCell(table, column, row);
    switch (GetWidth(column->kind)) {
    case 1:
        return cell[0];
    case 2:
        return Read16(cell);
    case 4:
        return Read32(cell);
    }
    return (int64_t)Read32(cell) << 32 | Read32(cell + 4);
}

static int CompareFiles(const void *a, const void *b)
{
    return strcmp(((const ArchiveFile *)a)->name, ((const ArchiveFile *)b)->name);
}

static int TakeFiles(Archive *archive, const Table *table, int64_t base)
{
    Column folder, name, size, offset;
    int i;
    if (!FindColumn(table, "DirName", &folder) || !FindColumn(table, "FileName", &name) || folder.kind != KIND_TEXT ||
        name.kind != KIND_TEXT || !FindColumn(table, "FileSize", &size) || !FindColumn(table, "FileOffset", &offset))
        return 0;
    archive->files = calloc((size_t)table->rowCount + 1, sizeof(*archive->files));
    for (i = 0; archive->files && i < table->rowCount; i++) {
        const char *first = GetText(table, Read32(GetCell(table, &folder, i)));
        const char *second = GetText(table, Read32(GetCell(table, &name, i)));
        ArchiveFile *file = &archive->files[i];
        const int64_t length = GetNumber(table, &size, i);
        file->name = malloc(strlen(first) + strlen(second) + 2);
        if (!file->name || length > LARGEST_FILE)
            return 0;
        strcpy(file->name, first);
        if (*first)
            strcat(file->name, "/");
        strcat(file->name, second);
        file->size = (int)length;
        file->offset = base + GetNumber(table, &offset, i);
        archive->count++;
    }
    if (archive->files)
        qsort(archive->files, (size_t)archive->count, sizeof(*archive->files), CompareFiles);
    return archive->files != 0;
}

int Archive_Open(Archive *archive, ArchiveReader read, void *source)
{
    Table head, list;
    Column tocColumn, contentColumn;
    uint8_t mark[4];
    int isGood = 0;
    memset(archive, 0, sizeof(*archive));
    memset(&list, 0, sizeof(list));
    archive->read = read;
    archive->source = source;
    if (read(source, 0, mark, 4) != 4 || memcmp(mark, "CPK ", 4))
        return 0;
    if (LoadTable(&head, archive, 0) && head.rowCount > 0 && FindColumn(&head, "TocOffset", &tocColumn) &&
        FindColumn(&head, "ContentOffset", &contentColumn)) {
        const int64_t toc = GetNumber(&head, &tocColumn, 0);
        const int64_t content = GetNumber(&head, &contentColumn, 0);
        isGood = LoadTable(&list, archive, toc) && TakeFiles(archive, &list, content && content < toc ? content : toc);
    }
    free(head.data);
    free(list.data);
    if (!isGood)
        Archive_Close(archive);
    return isGood;
}

void Archive_Close(Archive *archive)
{
    int i;
    for (i = 0; i < archive->count; i++)
        free(archive->files[i].name);
    free(archive->files);
    archive->files = 0;
    archive->count = 0;
}

const ArchiveFile *Archive_Find(const Archive *archive, const char *name)
{
    ArchiveFile wanted;
    wanted.name = (char *)name;
    return archive->count ? bsearch(&wanted, archive->files, (size_t)archive->count, sizeof(wanted), CompareFiles) : 0;
}

// The bits are read from the end to the start, and the file is written in the same direction.
typedef struct Bits {
    const uint8_t *data;
    int at;
    uint32_t pool;
    int left;
} Bits;

static uint32_t TakeBits(Bits *bits, int count)
{
    while (bits->left < count) {
        bits->pool = bits->pool << 8 | (bits->at >= 0 ? bits->data[bits->at] : 0);
        bits->at--;
        bits->left += 8;
    }
    bits->left -= count;
    return bits->pool >> bits->left & ((1u << count) - 1);
}

static int ReadLength(Bits *bits)
{
    static const int widths[] = {2, 3, 5, 8};
    int length = 3;
    unsigned int i;
    uint32_t part = 0;
    for (i = 0; i < sizeof(widths) / sizeof(widths[0]); i++) {
        part = TakeBits(bits, widths[i]);
        length += (int)part;
        if (part != (1u << widths[i]) - 1)
            return length;
    }
    while (part == 255 && bits->at >= 0) {
        part = TakeBits(bits, 8);
        length += (int)part;
    }
    return length;
}

static uint8_t *Decompress(const uint8_t *data, int size, int *fullSize)
{
    const uint32_t full = ReadLow32(data + 8);
    const uint32_t packed = ReadLow32(data + 12);
    Bits bits = {data + COMPRESSED_HEAD, 0, 0, 0};
    uint8_t *out;
    int to;
    if (full > LARGEST_FILE || packed > (uint32_t)size || packed + COMPRESSED_HEAD + PLAIN_START > (uint32_t)size)
        return 0;
    *fullSize = (int)full + PLAIN_START;
    out = malloc((size_t)*fullSize);
    if (!out)
        return 0;
    memcpy(out, data + COMPRESSED_HEAD + packed, PLAIN_START);
    bits.at = (int)packed - 1;
    for (to = *fullSize - 1; to >= PLAIN_START;) {
        if (!TakeBits(&bits, 1)) {
            out[to--] = (uint8_t)TakeBits(&bits, 8);
        } else {
            int from = to + (int)TakeBits(&bits, 13) + 3;
            int length = ReadLength(&bits);
            for (; length && to >= PLAIN_START; length--, from--)
                out[to--] = from < *fullSize ? out[from] : 0;
        }
    }
    return out;
}

// Some tools leave the mark out, and the game does not miss it. The sizes still tell.
static int IsCompressed(const uint8_t *data, int size)
{
    static const uint8_t noMark[8];
    if (size < COMPRESSED_HEAD + PLAIN_START)
        return 0;
    return !memcmp(data, COMPRESSED_MARK, 8) ||
           (!memcmp(data, noMark, 8) && ReadLow32(data + 12) == (uint32_t)(size - COMPRESSED_HEAD - PLAIN_START) && ReadLow32(data + 8));
}

uint8_t *Archive_Load(const Archive *archive, const ArchiveFile *file, int *size)
{
    uint8_t *data = malloc((size_t)file->size + 1);
    uint8_t *full;
    *size = file->size;
    if (!data || archive->read(archive->source, file->offset, data, file->size) != file->size) {
        free(data);
        return 0;
    }
    if (!IsCompressed(data, file->size))
        return data;
    full = Decompress(data, file->size, size);
    free(data);
    return full;
}
