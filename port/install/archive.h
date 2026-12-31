// Reads the game's archive (GAME.DNS, a CPK file of CRI) for the installation. The game itself uses CRI's own library.
#ifndef PORT_ARCHIVE_H
#define PORT_ARCHIVE_H

#include <stdint.h>

// Reads from the file with the archive, wherever that is. Returns how many bytes it got.
typedef int (*ArchiveReader)(void *source, int64_t offset, void *to, int size);

typedef struct ArchiveFile {
    // With its folder, such as pack/title.pak
    char *name;
    int64_t offset;
    // As it is stored, which is often compressed
    int size;
} ArchiveFile;

typedef struct Archive {
    ArchiveReader read;
    void *source;
    // Sorted by name
    ArchiveFile *files;
    int count;
} Archive;

// Returns 0 when this is no archive or it is encrypted. An opened archive has to be closed.
int Archive_Open(Archive *archive, ArchiveReader read, void *source);
void Archive_Close(Archive *archive);
const ArchiveFile *Archive_Find(const Archive *archive, const char *name);
// The contents of a file, decompressed, to be freed by the caller, or 0
uint8_t *Archive_Load(const Archive *archive, const ArchiveFile *file, int *size);

#endif
