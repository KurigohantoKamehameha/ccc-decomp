#include "install.h"

#include "../platform/platform.h"
#include "../psp/game_data.h"
#include "../psp/hash.h"
#include "../psp/pack.h"
#include "../setup/setup.h"
#include "disc.h"
#include "english_patch.h"
#include "game_cipher.h"
#include "translation.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHUNK 0x100000
#define MOST_BLOCKS 0x10000
#define GAME_ID "NPJH-50505"
#define MOST_EXECUTABLE 0x1000000
#define MOST_MOVIE 0x4000000
#define ENCRYPTED_MARK "\0PGD"
// The executable of the Japanese disc as it is there. The English patch is made for this one.
#define DISC_EXECUTABLE_PATH "PSP_GAME/SYSDIR/DISC.BIN"
#define DISC_EXECUTABLE_MARK 0xD305C3865CEBB6EAull

typedef struct DataFile {
    const char *path;
    int64_t offset;
    int64_t size;
    int isEncrypted;
} DataFile;

// All the game reads from its disc. Nearly everything is in the archive.
#define ARCHIVE 0
static DataFile s_Files[] = {
    {"PSP_GAME/INSDIR/GAME.DNS", 0, 0, 0},
    {"PSP_GAME/USRDIR/MOVIE/DEMO01.PMF", 0, 0, 0},
    {"PSP_GAME/USRDIR/MOVIE/DEMO02.PMF", 0, 0, 0},
};
#define FILE_COUNT ((int)(sizeof(s_Files) / sizeof(s_Files[0])))

static const char s_WrongPatch[] = "This English patch cannot be used. It has to be version 1.0 for Fate/Extra CCC, from December 2023.";
static const char s_OtherVersion[] =
    "This executable belongs to another version of the game. It has to be the one of the Japanese disc (NPJH-50505), unchanged.";
static const char s_UnknownFile[] =
    "This file is no disc image (.iso), no decrypted executable of the game (EBOOT.BIN), no texture pack and no English patch (.zip).";

static const char s_Damaged[] = "The disc image cannot be read to its end. It may be damaged.";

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
    return IsThere(GAME_DATA_PATH) || IsThere(ENGLISH_FOLDER "/" TRANSLATED_EXECUTABLE) ||
            IsThere(CHINESE_FOLDER "/" TRANSLATED_EXECUTABLE) ?
        INSTALL_COMPLETE : INSTALL_NEEDS_EXECUTABLE;
}

// Reads a file of the disc as the game sees it.
static int ReadData(const DataFile *data, int64_t offset, void *to, int size)
{
    static uint8_t blocks[MOST_BLOCKS];
    int done = 0;
    if (!data->isEncrypted)
        return Disc_Read(data->offset + offset, to, size);
    while (done < size) {
        const int before = (int)((offset + done) % GAME_CIPHER_BLOCK);
        const int64_t at = offset + done - before;
        const int part = size - done < MOST_BLOCKS - before ? size - done : MOST_BLOCKS - before;
        const int whole = (before + part + GAME_CIPHER_BLOCK - 1) / GAME_CIPHER_BLOCK * GAME_CIPHER_BLOCK;
        if (Disc_Read(data->offset + GAME_CIPHER_HEAD + at, blocks, whole) != whole)
            return done;
        GameCipher_OpenArchive(blocks, whole, at);
        memcpy((uint8_t *)to + done, blocks + before, (size_t)part);
        done += part;
    }
    return size;
}

// Most images have the archive encrypted.
static int CheckArchive(DataFile *archive)
{
    uint8_t head[GAME_CIPHER_HEAD];
    archive->isEncrypted = 0;
    if (Disc_Read(archive->offset, head, sizeof(head)) != sizeof(head) || memcmp(head, ENCRYPTED_MARK, 4))
        return 1;
    if (!GameCipher_IsArchive(head) || archive->size < GAME_CIPHER_HEAD + (int64_t)GAME_CIPHER_ARCHIVE_SIZE)
        return 0;
    archive->isEncrypted = 1;
    archive->size = GAME_CIPHER_ARCHIVE_SIZE;
    return 1;
}

// A copy or download that broke off lacks the end of a file.
static int HasEnd(int64_t offset, int64_t size)
{
    char last;
    return size <= 0 || Disc_Read(offset + size - 1, &last, 1) == 1;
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
        if (!HasEnd(s_Files[i].offset, s_Files[i].size))
            return s_Damaged;
        if (i == ARCHIVE && !CheckArchive(&s_Files[i]))
            return "GAME.DNS on this disc image is encrypted in an unknown way. Is it an unchanged image of your game?";
        s_Total += s_Files[i].size;
    }
    return Disc_Find(GAME_DATA_PATH, &offset, &size) && !HasEnd(offset, size) ? s_Damaged : 0;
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
    char part[160];
    int64_t at = 0;
    PlatformFile *file;
    GetPartName(part, sizeof(part), data);
    file = Platform_Open(PLATFORM_FOLDER_DATA, part, 1);
    if (!file)
        return "The data folder next to the program cannot be written to.";
    while (at < data->size && !problem) {
        int size = data->size - at < CHUNK ? (int)(data->size - at) : CHUNK;
        if (ReadData(data, at, chunk, size) != size)
            problem = s_Damaged;
        else if (Platform_Write(file, chunk, size) != size)
            problem = "The data could not be written. Is the drive full? The game needs about 1 GB.";
        at += size;
        s_Done += size;
        if (!problem && !Setup_ShowProgress("Installing the game's data", (int)(s_Done * 100 / s_Total)))
            problem = "The installation was cancelled.";
    }
    if (!Platform_Close(file) && !problem)
        problem = "The data could not be written. Is the drive full? The game needs about 1 GB.";
    return problem;
}

static const char *SaveExecutable(const char *path, const uint8_t *data, int size)
{
    char part[160];
    PlatformFile *file;
    int isGood;
    snprintf(part, sizeof(part), "%s.part", path);
    file = Platform_Open(PLATFORM_FOLDER_DATA, part, 1);
    isGood = file && Platform_Write(file, data, size) == size;
    if (file)
        isGood &= Platform_Close(file);
    if (isGood && Platform_Rename(PLATFORM_FOLDER_DATA, part, path))
        return 0;
    Platform_Remove(PLATFORM_FOLDER_DATA, part);
    return "The data folder next to the program cannot be written to.";
}

// Returns the whole file, to be freed, or 0 when there is none.
static uint8_t *LoadWhole(PlatformFolder folder, const char *path, int most, int *size)
{
    PlatformFile *file = Platform_Open(folder, path, 0);
    const int64_t length = file ? Platform_GetSize(file) : 0;
    uint8_t *data = length > 0 && length <= most ? malloc((size_t)length) : 0;
    *size = (int)length;
    if (data && Platform_ReadAt(file, 0, data, *size) != *size) {
        free(data);
        data = 0;
    }
    if (file)
        Platform_Close(file);
    return data;
}

static uint8_t *LoadExecutable(PlatformFolder folder, const char *path, int *size)
{
    return LoadWhole(folder, path, MOST_EXECUTABLE, size);
}

static int IsTranslation(GameDataKind kind)
{
    return kind == GAME_DATA_ENGLISH || kind == GAME_DATA_CHINESE;
}

static Language GetLanguage(GameDataKind kind)
{
    return kind == GAME_DATA_ENGLISH ? LANGUAGE_ENGLISH : kind == GAME_DATA_CHINESE ? LANGUAGE_CHINESE : LANGUAGE_JAPANESE;
}

static GameDataKind GetInstalledKind(void)
{
    int size;
    uint8_t *data = LoadExecutable(PLATFORM_FOLDER_DATA, GAME_DATA_PATH, &size);
    const GameDataKind kind = data ? GameData_Check(data, size) : GAME_DATA_UNKNOWN;
    free(data);
    return kind;
}

static const char *DescribeExecutable(GameDataKind kind)
{
    switch (kind) {
    case GAME_DATA_GOOD:
        return 0;
    case GAME_DATA_ENGLISH:
        return "For the English version, please choose the disc image with the patch, or the ZIP file of the patch, instead.";
    case GAME_DATA_CHINESE:
        return "For the Chinese version, please choose its disc image instead.";
    case GAME_DATA_ENCRYPTED:
        return "This executable is still encrypted. Please choose a decrypted one.";
    case GAME_DATA_OTHER:
        return s_OtherVersion;
    default:
        return s_UnknownFile;
    }
}

static const char *InstallExecutable(const char *path)
{
    const char *problem;
    int size;
    uint8_t *data = LoadExecutable(PLATFORM_FOLDER_NONE, path, &size);
    const GameDataKind kind = data ? GameData_Check(data, size) : GAME_DATA_UNKNOWN;
    problem = DescribeExecutable(kind);
    if (!problem && IsTranslation(GetInstalledKind()))
        problem = "For the Japanese version, the Japanese disc image is needed first.";
    if (!problem)
        problem = SaveExecutable(GAME_DATA_PATH, data, size);
    free(data);
    return problem;
}

// On most images it is encrypted. The English patch needs it that way, so it is opened later.
static uint8_t *LoadExecutableFromDisc(int *length, GameDataKind *kind)
{
    int64_t offset, size;
    uint8_t *data = 0;
    *kind = GAME_DATA_UNKNOWN;
    if (!Disc_Find(GAME_DATA_PATH, &offset, &size) || size <= 0 || size > MOST_EXECUTABLE)
        return 0;
    data = malloc((size_t)size);
    *length = (int)size;
    if (data && Disc_Read(offset, data, *length) == *length)
        *kind = GameData_Check(data, *length);
    return data;
}

static int ReadInstalledArchive(void *file, int64_t offset, void *to, int size)
{
    return Platform_ReadAt(file, offset, to, size);
}

static int ReadArchiveOnDisc(void *unused, int64_t offset, void *to, int size)
{
    (void)unused;
    return ReadData(&s_Files[ARCHIVE], offset, to, size);
}

static int IsSameAsInstalled(const DataFile *data)
{
    static uint8_t chunks[2][CHUNK];
    PlatformFile *file = Platform_Open(PLATFORM_FOLDER_DATA, data->path, 0);
    int isSame = file && Platform_GetSize(file) == data->size;
    int64_t at;
    for (at = 0; isSame && at < data->size; at += CHUNK) {
        const int size = data->size - at < CHUNK ? (int)(data->size - at) : CHUNK;
        isSame = Platform_ReadAt(file, at, chunks[0], size) == size && ReadData(data, at, chunks[1], size) == size &&
                 !memcmp(chunks[0], chunks[1], (size_t)size);
    }
    if (file)
        Platform_Close(file);
    return isSame;
}

static void GetTranslatedPath(char *out, size_t size, Language language, const char *path)
{
    snprintf(out, size, "%s/%s", GameData_GetFolder(language), path);
}

static const char *SaveTranslatedExecutable(Language language, const uint8_t *data, int size)
{
    char path[64];
    GetTranslatedPath(path, sizeof(path), language, TRANSLATED_EXECUTABLE);
    return SaveExecutable(path, data, size);
}

// The movies of a translation lie under the same names in its folder.
static const char *CopyTranslatedMovies(Language language)
{
    const char *problem = 0;
    char path[128];
    int i;
    for (i = ARCHIVE + 1; i < FILE_COUNT && !problem; i++) {
        DataFile movie = s_Files[i];
        if (IsSameAsInstalled(&movie))
            continue;
        GetTranslatedPath(path, sizeof(path), language, s_Files[i].path);
        movie.path = path;
        problem = CopyFile(&movie);
        if (!problem) {
            char part[160];
            GetPartName(part, sizeof(part), &movie);
            if (!Platform_Rename(PLATFORM_FOLDER_DATA, part, path))
                problem = "The data folder next to the program cannot be written to.";
        }
    }
    return problem;
}

static const char *CompareWithInstalled(Language language, int isTranslationOnDisc)
{
    const char *problem = "The installed data cannot be read.";
    PlatformFile *archive = Platform_Open(PLATFORM_FOLDER_DATA, s_Files[ARCHIVE].path, 0);
    if (!archive)
        return problem;
    problem = isTranslationOnDisc ? Translation_Install(language, ReadInstalledArchive, archive, ReadArchiveOnDisc, 0) :
                                    Translation_Install(language, ReadArchiveOnDisc, 0, ReadInstalledArchive, archive);
    Platform_Close(archive);
    return problem;
}

// The Japanese version is there and the disc image is a translated one. The executable comes last, as it says that all is there.
static const char *AddTranslation(Language language, const uint8_t *executable, int size)
{
    const char *problem;
    Translation_Remove(language);
    problem = CompareWithInstalled(language, 1);
    if (!problem)
        problem = CopyTranslatedMovies(language);
    return problem ? problem : SaveTranslatedExecutable(language, executable, size);
}

// The other way round: the translation moves into its folder before the Japanese version takes its place.
static void MoveTranslation(Language language)
{
    char path[128];
    int i;
    for (i = ARCHIVE + 1; i < FILE_COUNT; i++) {
        GetTranslatedPath(path, sizeof(path), language, s_Files[i].path);
        if (!IsSameAsInstalled(&s_Files[i]))
            Platform_Rename(PLATFORM_FOLDER_DATA, s_Files[i].path, path);
    }
    GetTranslatedPath(path, sizeof(path), language, TRANSLATED_EXECUTABLE);
    Platform_Rename(PLATFORM_FOLDER_DATA, GAME_DATA_PATH, path);
}

// The movies of the patch are made from those of the Japanese disc.
static const char *PatchMovies(void)
{
    const char *problem = 0;
    int i;
    for (i = ARCHIVE + 1; i < FILE_COUNT && !problem; i++) {
        char path[128];
        int size, newSize = 0;
        uint8_t *original = LoadWhole(PLATFORM_FOLDER_DATA, s_Files[i].path, MOST_MOVIE, &size);
        uint8_t *movie = original ? EnglishPatch_Apply(strrchr(s_Files[i].path, '/') + 1, original, size, &newSize) : 0;
        GetTranslatedPath(path, sizeof(path), LANGUAGE_ENGLISH, s_Files[i].path);
        problem = movie ? SaveExecutable(path, movie, newSize) : s_WrongPatch;
        free(original);
        free(movie);
    }
    return problem;
}

int Install_CanPatch(void)
{
    return IsThere(DISC_EXECUTABLE_PATH) && IsThere(s_Files[ARCHIVE].path);
}

const char *Install_AddPatch(const char *path, int options)
{
    PlatformFile *archive = Platform_Open(PLATFORM_FOLDER_DATA, s_Files[ARCHIVE].path, 0);
    int size = 0, newSize = 0;
    uint8_t *original = LoadExecutable(PLATFORM_FOLDER_DATA, DISC_EXECUTABLE_PATH, &size);
    uint8_t *executable = 0;
    const char *problem = 0;
    if (!archive || !original) {
        problem = "For the English patch, please install the original Japanese disc image first.";
    } else if (Hash_Make64(original, size, 0) != DISC_EXECUTABLE_MARK) {
        problem = "The English patch only fits the disc version, and the installed game is another one, such as that of the PlayStation Store.";
    } else if (!EnglishPatch_Open(path, options, ReadInstalledArchive, archive) ||
               !(executable = EnglishPatch_Apply("EBOOT.BIN", original, size, &newSize)) ||
               GameData_Check(executable, newSize) != GAME_DATA_ENGLISH) {
        problem = s_WrongPatch;
    } else {
        // The executable comes last, as it says that all is there.
        Translation_Remove(LANGUAGE_ENGLISH);
        problem = Translation_Install(LANGUAGE_ENGLISH, ReadInstalledArchive, archive, EnglishPatch_ReadArchive, 0);
        if (!problem)
            problem = PatchMovies();
        if (!problem)
            problem = SaveTranslatedExecutable(LANGUAGE_ENGLISH, executable, newSize);
    }
    EnglishPatch_Close();
    if (archive)
        Platform_Close(archive);
    free(original);
    free(executable);
    return problem;
}

// What is installed now can be a translation that stays beside the Japanese version. For none it is LANGUAGE_JAPANESE.
static const char *InstallDisc(Language kept)
{
    const int keepsOne = kept != LANGUAGE_JAPANESE;
    const char *problem = keepsOne ? CompareWithInstalled(kept, 0) : 0;
    char part[160];
    int i;
    for (i = 0; i < FILE_COUNT && !problem; i++)
        problem = CopyFile(&s_Files[i]);
    if (!problem && keepsOne)
        MoveTranslation(kept);
    for (i = 0; i < FILE_COUNT; i++) {
        GetPartName(part, sizeof(part), &s_Files[i]);
        if (problem)
            Platform_Remove(PLATFORM_FOLDER_DATA, part);
        else if (!Platform_Rename(PLATFORM_FOLDER_DATA, part, s_Files[i].path))
            problem = "The data folder next to the program cannot be written to.";
    }
    return problem;
}

static const char *InstallPack(const char *path)
{
    static char chunk[CHUNK];
    static const char part[] = PACK_FILE ".part";
    const char *problem = 0;
    int64_t at = 0;
    PlatformFile *from = Platform_Open(PLATFORM_FOLDER_NONE, path, 0);
    PlatformFile *to = Platform_Open(PLATFORM_FOLDER_MODS, part, 1);
    const int64_t whole = from ? Platform_GetSize(from) : 0;
    if (!to)
        problem = "The mods folder next to the program cannot be written to.";
    while (at < whole && !problem) {
        const int size = whole - at < CHUNK ? (int)(whole - at) : CHUNK;
        if (Platform_ReadAt(from, at, chunk, size) != size)
            problem = "The texture pack cannot be read to its end.";
        else if (Platform_Write(to, chunk, size) != size)
            problem = "The texture pack could not be written. Is the drive full?";
        at += size;
        if (!problem && !Setup_ShowProgress("Copying the texture pack", (int)(at * 100 / whole)))
            problem = "The installation was cancelled.";
    }
    if (from)
        Platform_Close(from);
    if (to && !Platform_Close(to) && !problem)
        problem = "The texture pack could not be written. Is the drive full?";
    if (!problem && !Platform_Rename(PLATFORM_FOLDER_MODS, part, PACK_FILE))
        problem = "The mods folder next to the program cannot be written to.";
    if (problem)
        Platform_Remove(PLATFORM_FOLDER_MODS, part);
    return problem;
}

static const char *CheckExecutableFile(const char *path)
{
    int size;
    uint8_t *data = LoadExecutable(PLATFORM_FOLDER_NONE, path, &size);
    const char *problem = DescribeExecutable(data ? GameData_Check(data, size) : GAME_DATA_UNKNOWN);
    free(data);
    return problem;
}

const char *Install_Check(const char *path, InstallFile *kind)
{
    const char *problem;
    GameDataKind executable;
    int size;
    *kind = EnglishPatch_Check(path) ? INSTALL_FILE_PATCH : Pack_Check(path) ? INSTALL_FILE_TEXTURES : INSTALL_FILE_UNKNOWN;
    if (*kind != INSTALL_FILE_UNKNOWN)
        return 0;
    if (!Disc_Open(path)) {
        problem = CheckExecutableFile(path);
        *kind = problem ? INSTALL_FILE_UNKNOWN : INSTALL_FILE_EXECUTABLE;
        return problem;
    }
    problem = CheckDisc();
    if (!problem) {
        uint8_t *data = LoadExecutableFromDisc(&size, &executable);
        const int isFromDisc = data && Hash_Make64(data, size, 0) == DISC_EXECUTABLE_MARK;
        *kind = executable == GAME_DATA_ENGLISH ? INSTALL_FILE_ENGLISH :
            executable == GAME_DATA_CHINESE ? INSTALL_FILE_CHINESE :
            isFromDisc                                                                        ? INSTALL_FILE_JAPANESE :
            executable == GAME_DATA_GOOD || (data && GameCipher_OpenExecutable(data, &size)) ? INSTALL_FILE_JAPANESE_ALONE :
                                                                                                INSTALL_FILE_JAPANESE_LOCKED;
        free(data);
    }
    Disc_Close();
    return problem;
}

// The image is new and all of its files are there. The encrypted executable is kept for the English patch.
static const char *KeepExecutable(uint8_t *executable, int size, GameDataKind kind)
{
    const char *problem = 0;
    Platform_Remove(PLATFORM_FOLDER_DATA, DISC_EXECUTABLE_PATH);
    if (kind == GAME_DATA_ENCRYPTED) {
        problem = SaveExecutable(DISC_EXECUTABLE_PATH, executable, size);
        if (GameCipher_OpenExecutable(executable, &size))
            kind = GameData_Check(executable, size);
    }
    if (problem || (kind != GAME_DATA_GOOD && !IsTranslation(kind)))
        return problem;
    return SaveExecutable(GAME_DATA_PATH, executable, size);
}

const char *Install_Run(const char *path)
{
    const char *problem;
    uint8_t *executable;
    GameDataKind kind;
    int size;
    if (EnglishPatch_Check(path))
        return Install_AddPatch(path, 0);
    if (Pack_Check(path))
        return InstallPack(path);
    if (!Disc_Open(path))
        return InstallExecutable(path);
    problem = CheckDisc();
    s_Done = 0;
    if (!problem) {
        executable = LoadExecutableFromDisc(&size, &kind);
        const GameDataKind installed = GetInstalledKind();
        const int hasJapanese = installed == GAME_DATA_GOOD || (installed == GAME_DATA_UNKNOWN && Install_CanPatch());
        if (IsTranslation(kind) && hasJapanese) {
            problem = AddTranslation(GetLanguage(kind), executable, size);
        } else if (IsTranslation(kind) && IsTranslation(installed) && kind != installed) {
            problem = "To add a second language, please install the original Japanese disc image first.";
        } else if (kind == GAME_DATA_OTHER && (hasJapanese || IsTranslation(installed))) {
            problem = s_OtherVersion;
        } else {
            problem = InstallDisc(IsTranslation(kind) ? LANGUAGE_JAPANESE : GetLanguage(installed));
            if (!problem)
                problem = KeepExecutable(executable, size, kind);
        }
        free(executable);
    }
    Disc_Close();
    return problem;
}
