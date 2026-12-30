// Files: disc0: is the disc image, ms0: (the memory stick) is the save folder.
#include "../platform/platform.h"
#include "disc.h"
#include "kernel.h"

#include <string.h>

#define MAX_FILES 32
// 0 to 2 are the console.
#define FIRST_HANDLE 3
#define ERROR_NOT_FOUND ((int)0x80010002)
#define ERROR_BAD_HANDLE ((int)0x80010009)
#define ERROR_TOO_MANY ((int)0x80010018)
#define OPEN_WRITE 2
#define IOCTL_SET_KEY 0x04100001
#define DEVCTL_REGISTER_STICK_CALLBACK 0x02415821
#define STICK_INSERTED 1
#define DRIVE_READY 0x32

typedef struct File {
    int used;
    int onDisc;
    int64_t start;
    int64_t size;
    int64_t position;
    PlatformFile *file;
} File;

static File s_Files[MAX_FILES];

static File *GetFile(int handle)
{
    int index = handle - FIRST_HANDLE;
    return index >= 0 && index < MAX_FILES && s_Files[index].used ? &s_Files[index] : 0;
}

static const char *SkipDevice(const char *path, int *onDisc)
{
    const char *colon = strchr(path, ':');
    *onDisc = !strncmp(path, "disc0:", 6) || !strncmp(path, "umd", 3);
    path = colon ? colon + 1 : path;
    while (*path == '/')
        path++;
    return path;
}

static int OpenFile(File *file, const char *path, int forWriting)
{
    memset(file, 0, sizeof(*file));
    path = SkipDevice(path, &file->onDisc);
    if (file->onDisc)
        return Disc_Find(path, &file->start, &file->size);
    file->file = Platform_Open(PLATFORM_FOLDER_SAVE, path, forWriting);
    if (!file->file)
        return 0;
    file->size = Platform_GetSize(file->file);
    return 1;
}

int sceIoOpen(const char *path, int flags, int mode)
{
    int i;
    (void)mode;
    for (i = 0; i < MAX_FILES && s_Files[i].used; i++) {
    }
    if (i == MAX_FILES)
        return ERROR_TOO_MANY;
    if (!OpenFile(&s_Files[i], path, flags & OPEN_WRITE))
        return ERROR_NOT_FOUND;
    s_Files[i].used = 1;
    return i + FIRST_HANDLE;
}

int sceIoClose(int handle)
{
    File *file = GetFile(handle);
    if (!file)
        return ERROR_BAD_HANDLE;
    if (file->file)
        Platform_Close(file->file);
    file->used = 0;
    return 0;
}

long long sceIoLseek(int handle, long long offset, int origin)
{
    File *file = GetFile(handle);
    if (!file)
        return ERROR_BAD_HANDLE;
    if (origin == 1)
        offset += file->position;
    else if (origin == 2)
        offset += file->size;
    file->position = offset;
    return offset;
}

int sceIoRead(int handle, void *to, unsigned int size)
{
    File *file = GetFile(handle);
    int done;
    if (!file)
        return ERROR_BAD_HANDLE;
    if (file->position >= file->size)
        return 0;
    if (size > file->size - file->position)
        size = (unsigned int)(file->size - file->position);
    if (file->onDisc)
        done = Disc_Read(file->start + file->position, to, size);
    else
        done = Platform_ReadAt(file->file, file->position, to, size);
    if (done > 0)
        file->position += done;
    return done;
}

int sceIoWrite(int handle, const void *from, unsigned int size)
{
    File *file = GetFile(handle);
    int done;
    if (handle == 1 || handle == 2) {
        Kernel_Log("%.*s", (int)size, (const char *)from);
        return size;
    }
    if (!file || !file->file)
        return ERROR_BAD_HANDLE;
    done = Platform_Write(file->file, from, size);
    if (done > 0)
        file->position += done;
    return done;
}

// Mode, attributes, size, three times and the place on the disc.
typedef struct FileStatus {
    int mode;
    unsigned int attributes;
    int64_t size;
    unsigned short times[3][8];
    unsigned int extra[6];
} FileStatus;

int sceIoGetstat(const char *path, FileStatus *status)
{
    File file;
    if (!OpenFile(&file, path, 0))
        return ERROR_NOT_FOUND;
    memset(status, 0, sizeof(*status));
    status->mode = 0x21FF;
    status->attributes = 0x20;
    status->size = file.size;
    status->extra[0] = (unsigned int)(file.start / 2048);
    if (file.file)
        Platform_Close(file.file);
    return 0;
}

int sceIoIoctl(int handle, unsigned int command, void *in, int inSize, void *out, int outSize)
{
    File *file = GetFile(handle);
    char magic[4];
    (void)in;
    (void)inSize;
    (void)out;
    (void)outSize;
    if (!file)
        return ERROR_BAD_HANDLE;
    if (command == IOCTL_SET_KEY && file->onDisc && Disc_Read(file->start, magic, 4) == 4 && !memcmp(magic, "\0PGD", 4))
        Platform_Fatal("GAME.DNS on this disc image is encrypted. The port needs an image where it is not.");
    return 0;
}

int sceIoDevctl(const char *device, unsigned int command, void *in, int inSize, void *out, int outSize)
{
    (void)device;
    (void)inSize;
    (void)out;
    (void)outSize;
    // The system reports a stick that is already there right away.
    if (command == DEVCTL_REGISTER_STICK_CALLBACK)
        Kernel_Notify(*(int *)in, STICK_INSERTED);
    return 0;
}

// The file library reports its errors through the game, which only formats the text.
void Psp_LogError(const char *text)
{
    static char last[512];
    if (!strncmp(text, last, sizeof(last) - 1))
        return;
    strncpy(last, text, sizeof(last) - 1);
    Kernel_Log("file library: %s", text);
}

int sceKernelStdin(void)
{
    return 0;
}

int sceKernelStdout(void)
{
    return 1;
}

int sceKernelStderr(void)
{
    return 2;
}

int sceUmdCheckMedium(void)
{
    return 1;
}

int sceUmdActivate(int mode, const char *device)
{
    (void)mode;
    (void)device;
    return 0;
}

int sceUmdGetDriveStat(void)
{
    return DRIVE_READY;
}

int sceUmdWaitDriveStatCB(int status, unsigned int timeout)
{
    (void)status;
    (void)timeout;
    Kernel_Enter();
    return 0;
}
