#include "install.h"

#include "../platform/platform.h"
#include "../psp/game_data.h"
#include "disc.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHUNK 0x100000
#define GAME_ID "NPJH-50505"
#define MOST_EXECUTABLE 0x1000000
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

static int IsThere(const char *path)
{
    PlatformFile *file = Platform_Open(PLATFORM_FOLDER_DATA, path, 0);
    if (file)
        Platform_Close(file);
    return file != 0;
}

InstallState Install_GetState(void)
{
    int i;
    for (i = 0; i < FILE_COUNT; i++) {
        if (!IsThere(s_Files[i].path))
            return INSTALL_NEEDS_IMAGE;
    }
    return IsThere(GAME_DATA_PATH) ? INSTALL_COMPLETE : INSTALL_NEEDS_EXECUTABLE;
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

static const char *SaveExecutable(const uint8_t *data, int size)
{
    static const char part[] = GAME_DATA_PATH ".part";
    PlatformFile *file = Platform_Open(PLATFORM_FOLDER_DATA, part, 1);
    int isGood = file && Platform_Write(file, data, size) == size;
    if (file)
        isGood &= Platform_Close(file);
    if (isGood && Platform_Rename(PLATFORM_FOLDER_DATA, part, GAME_DATA_PATH))
        return 0;
    Platform_Remove(PLATFORM_FOLDER_DATA, part);
    return "The data folder next to the program cannot be written to.";
}

static const char *InstallExecutable(const char *path)
{
    const char *problem = "This file is neither a disc image (.iso) nor the decrypted executable of the game (EBOOT.BIN).";
    PlatformFile *file = Platform_Open(PLATFORM_FOLDER_NONE, path, 0);
    const int64_t size = file ? Platform_GetSize(file) : 0;
    uint8_t *data = size > 0 && size <= MOST_EXECUTABLE ? malloc((size_t)size) : 0;
    if (data && Platform_ReadAt(file, 0, data, (int)size) == size) {
        const GameDataKind kind = GameData_Check(data, (int)size);
        if (kind == GAME_DATA_GOOD)
            problem = SaveExecutable(data, (int)size);
        else if (kind == GAME_DATA_ENCRYPTED)
            problem = "This executable is still encrypted. Please choose a decrypted one.";
        else if (kind == GAME_DATA_OTHER)
            problem = "This executable belongs to another version of the game. It has to be the one of the Japanese disc (NPJH-50505), unchanged.";
    }
    free(data);
    if (file)
        Platform_Close(file);
    return problem;
}

// Most images have it encrypted. That is no problem yet, because it can also come as a file of its own.
static void TakeExecutableFromDisc(void)
{
    int64_t offset, size;
    uint8_t *data;
    if (!Disc_Find(GAME_DATA_PATH, &offset, &size) || size <= 0 || size > MOST_EXECUTABLE)
        return;
    data = malloc((size_t)size);
    if (data && Disc_Read(offset, data, (int)size) == size && GameData_Check(data, (int)size) == GAME_DATA_GOOD)
        SaveExecutable(data, (int)size);
    free(data);
}

const char *Install_Run(const char *path)
{
    const char *problem;
    char part[128];
    int i;
    if (!Disc_Open(path))
        return InstallExecutable(path);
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
    if (!problem)
        TakeExecutableFromDisc();
    Disc_Close();
    return problem;
}
