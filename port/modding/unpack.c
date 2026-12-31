#include "unpack.h"

#include "../codec/png.h"
#include "../install/archive.h"
#include "../platform/platform.h"
#include "../psp/game_pack.h"
#include "../setup/setup.h"
#include "game_texture.h"
#include "zip.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int sceAtracSetDataAndGetID(const void *data, unsigned int size);
int sceAtracReleaseAtracID(int id);
int sceAtracDecodeData(int id, void *out, int *samples, int *isEnd, int *remaining);

#define ARCHIVE_PATH "PSP_GAME/INSDIR/GAME.DNS"
#define VOICES "cv/"
#define MUSIC "sound/"
#define SOUND_END ".at3"
#define RATE 44100
#define WAVE_HEAD 44
#define LOOP_SIZE 68
#define MOST_SAMPLES 2048
#define LONGEST_NAME 512
#define MOST_DEPTH 4
#define UNFINISHED ".part"
// The voices are too much for one ZIP file, which can hold 4 GB.
#define LARGEST_PART 3000000000ll

static const char *const s_Names[UNPACK_COUNT] = {"pictures", "music", "voices", "files"};
static const char s_Unreadable[] = "The installed data cannot be read.";
static const char s_Full[] = "The files for modding could not be written. Is the drive full?";

typedef struct Job {
    UnpackKind kind;
    ZipWriter zip;
    int part;
} Job;

static int ReadArchive(void *file, int64_t offset, void *to, int size)
{
    return Platform_ReadAt(file, offset, to, size);
}

static int EndsWith(const char *name, const char *end)
{
    size_t length = strlen(name);
    if (length < strlen(end))
        return 0;
    for (name += length - strlen(end); *end && tolower((unsigned char)*name) == *end; name++, end++) {
    }
    return !*end;
}

static uint8_t *Put32(uint8_t *to, uint32_t value)
{
    int i;
    for (i = 0; i < 4; i++)
        *to++ = (uint8_t)(value >> (i * 8));
    return to;
}

static uint32_t Read32(const uint8_t *p)
{
    return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24;
}

// Where the music repeats, in samples from its start as they are heard. The file counts from before that.
static int FindLoop(const uint8_t *data, int size, uint32_t *start, uint32_t *end)
{
    uint32_t first = 0;
    int at = 12, isFound = 0;
    while (at + 8 <= size && memcmp(data + at, "data", 4)) {
        const uint32_t length = Read32(data + at + 4);
        if (length > (uint32_t)(size - at - 8))
            break;
        if (!memcmp(data + at, "fact", 4) && length >= 8)
            first = Read32(data + at + 8 + (length >= 12 ? 8 : 4));
        if (!memcmp(data + at, "smpl", 4) && length >= 52 && Read32(data + at + 36)) {
            *start = Read32(data + at + 52);
            *end = Read32(data + at + 56);
            isFound = 1;
        }
        at += 8 + (int)((length + 1) & ~1u);
    }
    *start -= first;
    *end -= first;
    return isFound && (int32_t)*start >= 0 && *end > *start;
}

// The loop has to stand before the sound, because the game starts to play while it still loads.
static uint8_t *MakeWave(const uint8_t *data, int size, int *waveSize)
{
    const int id = size >= 24 ? sceAtracSetDataAndGetID(data, (unsigned int)size) : -1;
    const int channels = size >= 24 && data[22] == 1 ? 1 : 2;
    uint32_t loopStart, loopEnd;
    const int head = WAVE_HEAD + (id >= 0 && FindLoop(data, size, &loopStart, &loopEnd) ? LOOP_SIZE : 0);
    int room = 1 << 20, used = head, isEnd = 0, failed = 0;
    uint8_t *wave = id >= 0 ? malloc((size_t)room) : 0;
    uint8_t *to;
    while (wave && !isEnd && !failed) {
        int16_t samples[MOST_SAMPLES][2];
        int count = 0, remaining, i, channel;
        failed = sceAtracDecodeData(id, samples, &count, &isEnd, &remaining) != 0;
        if (used + count * 4 > room) {
            uint8_t *more = realloc(wave, (size_t)room * 2);
            if (!more)
                break;
            wave = more;
            room *= 2;
        }
        for (i = 0; i < count; i++) {
            for (channel = 0; channel < channels; channel++) {
                wave[used++] = (uint8_t)samples[i][channel];
                wave[used++] = (uint8_t)(samples[i][channel] >> 8);
            }
        }
    }
    if (id >= 0)
        sceAtracReleaseAtracID(id);
    if (!wave || !isEnd || failed) {
        free(wave);
        return 0;
    }
    memcpy(wave, "RIFF", 4);
    Put32(wave + 4, (uint32_t)used - 8);
    memcpy(wave + 8, "WAVEfmt ", 8);
    Put32(wave + 16, 16);
    Put32(wave + 20, 1 | (uint32_t)channels << 16);
    Put32(wave + 24, RATE);
    Put32(wave + 28, RATE * 2 * (uint32_t)channels);
    to = Put32(wave + 32, (uint32_t)channels * 2 | 16u << 16);
    if (head > WAVE_HEAD) {
        memset(to, 0, LOOP_SIZE);
        memcpy(to, "smpl", 4);
        Put32(to + 4, LOOP_SIZE - 8);
        Put32(to + 16, 1000000000 / RATE);
        // The note that plays it unchanged: middle C
        Put32(to + 20, 60);
        Put32(to + 36, 1);
        Put32(to + 52, loopStart);
        Put32(to + 56, loopEnd);
        to += LOOP_SIZE;
    }
    memcpy(to, "data", 4);
    Put32(to + 4, (uint32_t)(used - head));
    *waveSize = used;
    return wave;
}

static int AddPicture(Job *job, const char *name, const uint8_t *data, int size)
{
    char path[LONGEST_NAME];
    int width, height, pngSize, isFine = 1;
    uint32_t *pixels;
    uint8_t *png = 0;
    if (!GameTexture_ReadSize(data, size, &width, &height))
        return 1;
    pixels = malloc((size_t)width * height * sizeof(*pixels));
    if (pixels && GameTexture_Decode(data, size, pixels))
        png = Png_Encode(pixels, width, height, &pngSize);
    free(pixels);
    GamePack_GetPictureName(path, sizeof(path), name);
    // PNG files are compressed already.
    if (png)
        isFine = ZipWriter_Add(&job->zip, path, png, pngSize, 0);
    free(png);
    return isFine;
}

// Some packs hold the same file twice.
static int IsRepeated(const uint8_t *data, int size, int index, const char *name)
{
    GamePack pack;
    GamePackFile file;
    if (!GamePack_Open(&pack, data, size))
        return 0;
    while (pack.index < index) {
        GamePack_Next(&pack, &file);
        if (!strcmp(file.name, name))
            return 1;
    }
    return 0;
}

static int AddFile(Job *job, const char *name, const uint8_t *data, int size, int depth)
{
    uint8_t *plain = 0;
    GamePack pack;
    int i, isFine = 1;
    if (GamePack_IsCompressed(data, size)) {
        plain = GamePack_Decompress(data, size, &size);
        data = plain ? plain : data;
        size = plain ? size : 0;
    }
    if (depth < MOST_DEPTH && GamePack_Open(&pack, data, size)) {
        for (i = 0; i < pack.count && isFine; i++) {
            char path[LONGEST_NAME];
            GamePackFile file;
            GamePack_Next(&pack, &file);
            // An empty file without a name stands for nothing.
            if (!file.size || !file.name[0] || IsRepeated(data, size, i, file.name))
                continue;
            snprintf(path, sizeof(path), "%s/%s", name, file.name);
            isFine = AddFile(job, path, file.data, file.size, depth + 1);
        }
    } else if (job->kind == UNPACK_PICTURES) {
        isFine = AddPicture(job, name, data, size);
    } else {
        isFine = ZipWriter_Add(&job->zip, name, data, size, 1);
    }
    free(plain);
    return isFine;
}

static int AddSound(Job *job, const char *name, const uint8_t *data, int size)
{
    char path[LONGEST_NAME];
    int waveSize, isFine;
    uint8_t *wave = MakeWave(data, size, &waveSize);
    if (!wave)
        return ZipWriter_Add(&job->zip, name, data, size, 0);
    snprintf(path, sizeof(path), "%.*s.wav", (int)(strlen(name) - strlen(SOUND_END)), name);
    isFine = ZipWriter_Add(&job->zip, path, wave, waveSize, 0);
    free(wave);
    return isFine;
}

static int IsWanted(UnpackKind kind, const char *name)
{
    const int isSound = EndsWith(name, SOUND_END);
    switch (kind) {
    case UNPACK_VOICES:
        return isSound && !strncmp(name, VOICES, strlen(VOICES));
    case UNPACK_MUSIC:
        return isSound && !strncmp(name, MUSIC, strlen(MUSIC));
    default:
        return !isSound;
    }
}

int Unpack_FindKind(const char *name)
{
    int kind = UNPACK_COUNT - 1;
    while (kind >= 0 && strcmp(name, s_Names[kind]))
        kind--;
    return kind;
}

static void GetZipName(char *out, size_t size, UnpackKind kind, int part, const char *end)
{
    if (part > 1)
        snprintf(out, size, "%s %d.zip%s", s_Names[kind], part, end);
    else
        snprintf(out, size, "%s.zip%s", s_Names[kind], end);
}

static void StartPart(Job *job)
{
    char path[64];
    GetZipName(path, sizeof(path), job->kind, ++job->part, UNFINISHED);
    ZipWriter_Start(&job->zip, Platform_Open(PLATFORM_FOLDER_MODDING, path, 1));
}

// The file only gets its real name when it is complete.
static int FinishPart(Job *job, int isWanted)
{
    char from[64], to[64];
    int isFine = ZipWriter_Finish(&job->zip) && isWanted;
    GetZipName(from, sizeof(from), job->kind, job->part, UNFINISHED);
    GetZipName(to, sizeof(to), job->kind, job->part, "");
    isFine = isFine && Platform_Rename(PLATFORM_FOLDER_MODDING, from, to);
    if (!isFine)
        Platform_Remove(PLATFORM_FOLDER_MODDING, from);
    return isFine;
}

const char *Unpack_Run(UnpackKind kind)
{
    static const char *const texts[UNPACK_COUNT] = {"Unpacking the pictures for modding", "Unpacking the music for modding",
        "Unpacking the voices for modding", "Unpacking the files for modding"};
    const char *problem = 0;
    PlatformFile *file = Platform_Open(PLATFORM_FOLDER_DATA, ARCHIVE_PATH, 0);
    Job job = {0};
    Archive archive;
    int i, wanted = 0, done = 0;
    if (!file || !Archive_Open(&archive, ReadArchive, file)) {
        if (file)
            Platform_Close(file);
        return s_Unreadable;
    }
    for (i = 0; i < archive.count; i++)
        wanted += IsWanted(kind, archive.files[i].name);
    job.kind = kind;
    StartPart(&job);
    for (i = 0; i < archive.count && !problem; i++) {
        const char *name = archive.files[i].name;
        uint8_t *data;
        int size, isFine;
        if (!IsWanted(kind, name))
            continue;
        if (job.zip.size > LARGEST_PART) {
            if (!FinishPart(&job, 1))
                problem = s_Full;
            StartPart(&job);
        }
        data = Archive_Load(&archive, &archive.files[i], &size);
        isFine = data && (EndsWith(name, SOUND_END) ? AddSound(&job, name, data, size) : AddFile(&job, name, data, size, 0));
        if (!data)
            problem = s_Unreadable;
        else if (!isFine)
            problem = s_Full;
        free(data);
        if (!problem && !Setup_ShowProgress(texts[kind], (int)((int64_t)++done * 100 / wanted)))
            problem = "Unpacking was cancelled.";
    }
    if (!FinishPart(&job, !problem) && !problem)
        problem = s_Full;
    Archive_Close(&archive);
    Platform_Close(file);
    return problem;
}
