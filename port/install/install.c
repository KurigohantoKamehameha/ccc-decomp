#include "install.h"

#include "../platform/platform.h"
#include "disc.h"

#include <stdio.h>
#include <string.h>

#define CHUNK 0x100000
#define GAME_ID "NPJH-50505"
#define ENCRYPTED_MARK "\0PGD"

typedef struct DataFile {
    const char *path;
    int64_t offset;
    int64_t size;
} DataFile;

// All the game reads from its disc. Nearly everything is in the first one.
static DataFile s_Files[] = {
    {"PSP_GAME/INSDIR/GAME.DNS", 0, 0},
    {"PSP_GAME/USRDIR/MOVIE/DEMO01.PMF", 0, 0},
    {"PSP_GAME/USRDIR/MOVIE/DEMO02.PMF", 0, 0},
};
#define FILE_COUNT ((int)(sizeof(s_Files) / sizeof(s_Files[0])))

static int64_t s_Done;
static int64_t s_Total;

int Install_IsComplete(void)
{
    int i;
    for (i = 0; i < FILE_COUNT; i++) {
        PlatformFile *file = Platform_Open(PLATFORM_FOLDER_DATA, s_Files[i].path, 0);
        if (!file)
            return 0;
        Platform_Close(file);
    }
    return 1;
}

static const char *CheckDisc(void)
{
    char start[sizeof(GAME_ID) - 1];
    int64_t offset, size;
    int i;
    if (!Disc_Find("UMD_DATA.BIN", &offset, &size) || Disc_Read(offset, start, sizeof(start)) != sizeof(start) ||
        memcmp(start, GAME_ID, sizeof(start)))
        return "This is not the disc image of the Japanese Fate/Extra CCC (NPJH-50505).";
    s_Total = 0;
    for (i = 0; i < FILE_COUNT; i++) {
        if (!Disc_Find(s_Files[i].path, &s_Files[i].offset, &s_Files[i].size))
            return "This disc image is incomplete: a file of the game is missing.";
        s_Total += s_Files[i].size;
    }
    if (Disc_Read(s_Files[0].offset, start, 4) == 4 && !memcmp(start, ENCRYPTED_MARK, 4))
        return "GAME.DNS on this disc image is still encrypted. Please choose an image where it is decrypted.";
    return 0;
}

// Files keep this name until all of them are there, so a broken installation is never mistaken for a good one.
static void GetPartName(char *out, size_t size, const DataFile *file)
{
    snprintf(out, size, "%s.part", file->path);
}

static const char *CopyFile(const DataFile *data)
{
    static char chunk[CHUNK];
    const char *problem = 0;
    char part[128];
    int64_t at = 0;
    PlatformFile *file;
    GetPartName(part, sizeof(part), data);
    file = Platform_Open(PLATFORM_FOLDER_DATA, part, 1);
    if (!file)
        return "The data folder next to the program cannot be written to.";
    while (at < data->size && !problem) {
        int size = data->size - at < CHUNK ? (int)(data->size - at) : CHUNK;
        if (Disc_Read(data->offset + at, chunk, size) != size)
            problem = "The disc image cannot be read to its end. It may be damaged.";
        else if (Platform_Write(file, chunk, size) != size)
            problem = "The data could not be written. Is the drive full? The game needs about 1 GB.";
        at += size;
        s_Done += size;
        if (!problem && !Platform_ShowProgress("Installing the game's data", (int)(s_Done * 100 / s_Total)))
            problem = "The installation was cancelled.";
    }
    if (!Platform_Close(file) && !problem)
        problem = "The data could not be written. Is the drive full? The game needs about 1 GB.";
    return problem;
}

const char *Install_Run(const char *image)
{
    const char *problem;
    char part[128];
    int i;
    if (!Disc_Open(image))
        return "This file is not a disc image the installer can read. It has to be an .iso file.";
    problem = CheckDisc();
    s_Done = 0;
    for (i = 0; i < FILE_COUNT && !problem; i++)
        problem = CopyFile(&s_Files[i]);
    for (i = 0; i < FILE_COUNT; i++) {
        GetPartName(part, sizeof(part), &s_Files[i]);
        if (problem)
            Platform_Remove(PLATFORM_FOLDER_DATA, part);
        else if (!Platform_Rename(PLATFORM_FOLDER_DATA, part, s_Files[i].path))
            problem = "The data folder next to the program cannot be written to.";
    }
    Disc_Close();
    return problem;
}
