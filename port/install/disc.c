// Finds and reads files on the player's disc image (ISO 9660).
#include "disc.h"

#include "../platform/platform.h"

#include <ctype.h>
#include <string.h>

#define SECTOR 2048
#define VOLUME_SECTOR 16
#define ROOT_RECORD 156
#define RECORD_SECTOR 2
#define RECORD_SIZE 10
#define RECORD_FLAGS 25
#define RECORD_NAME_LENGTH 32
#define RECORD_NAME 33
#define FLAG_FOLDER 2

static PlatformFile *s_Image;

static uint32_t GetWord(const unsigned char *p)
{
    return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24;
}

int Disc_Open(const char *path)
{
    unsigned char id[6];
    s_Image = Platform_Open(PLATFORM_FOLDER_NONE, path, 0);
    if (!s_Image)
        return 0;
    if (Disc_Read(VOLUME_SECTOR * SECTOR, id, sizeof(id)) == sizeof(id) && !memcmp(id + 1, "CD001", 5))
        return 1;
    Disc_Close();
    return 0;
}

void Disc_Close(void)
{
    Platform_Close(s_Image);
    s_Image = 0;
}

int Disc_Read(int64_t offset, void *to, int size)
{
    return Platform_ReadAt(s_Image, offset, to, size);
}

static int IsNamed(const unsigned char *record, const char *name, int length)
{
    int i;
    int have = record[RECORD_NAME_LENGTH];
    // File names end with a version, such as ";1".
    for (i = 0; i < have && record[RECORD_NAME + i] != ';'; i++) {
        if (i >= length || toupper(record[RECORD_NAME + i]) != toupper((unsigned char)name[i]))
            return 0;
    }
    return i == length;
}

static int FindInFolder(uint32_t sector, uint32_t size, const char *name, int length, unsigned char *found)
{
    unsigned char data[SECTOR];
    uint32_t done;
    for (done = 0; done < size; done += SECTOR, sector++) {
        int at = 0;
        if (Disc_Read((int64_t)sector * SECTOR, data, SECTOR) != SECTOR)
            return 0;
        while (at + RECORD_NAME < SECTOR && data[at]) {
            if (IsNamed(data + at, name, length)) {
                memcpy(found, data + at, RECORD_NAME);
                return 1;
            }
            at += data[at];
        }
    }
    return 0;
}

int Disc_Find(const char *path, int64_t *offset, int64_t *size)
{
    unsigned char record[RECORD_NAME + 1];
    if (!s_Image || Disc_Read(VOLUME_SECTOR * SECTOR + ROOT_RECORD, record, sizeof(record)) != sizeof(record))
        return 0;
    while (*path) {
        int length;
        while (*path == '/')
            path++;
        length = (int)strcspn(path, "/");
        if (!length)
            break;
        if (!(record[RECORD_FLAGS] & FLAG_FOLDER) ||
            !FindInFolder(GetWord(record + RECORD_SECTOR), GetWord(record + RECORD_SIZE), path, length, record))
            return 0;
        path += length;
    }
    if (record[RECORD_FLAGS] & FLAG_FOLDER)
        return 0;
    *offset = (int64_t)GetWord(record + RECORD_SECTOR) * SECTOR;
    *size = GetWord(record + RECORD_SIZE);
    return 1;
}
