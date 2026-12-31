// Reads and writes ZIP files, which every computer can open.
#ifndef PORT_ZIP_H
#define PORT_ZIP_H

#include "../platform/platform.h"

typedef struct ZipEntry {
    char *name;
    uint32_t offset, packedSize, size;
    int isPacked;
} ZipEntry;

typedef struct Zip {
    PlatformFile *file;
    ZipEntry *entries;
    int count;
} Zip;

// Returns 0 when this is no ZIP file. The file belongs to the ZIP then and is closed with it.
int Zip_Open(Zip *zip, PlatformFile *file);
void Zip_Close(Zip *zip);
// The contents, to be freed by the caller, or 0
uint8_t *Zip_Load(const Zip *zip, const ZipEntry *entry);

typedef struct ZipWriter {
    PlatformFile *file;
    // The list at the end of the file, while it grows
    uint8_t *list;
    int listSize, listRoom;
    int count;
    int64_t size;
    int hasFailed;
} ZipWriter;

void ZipWriter_Start(ZipWriter *writer, PlatformFile *file);
// Returns 0 when the file cannot take more: it can hold 65,535 files and 4 GB.
int ZipWriter_Add(ZipWriter *writer, const char *name, const uint8_t *data, int size, int isPacked);
// Returns 0 when something could not be written. The file is closed in any case.
int ZipWriter_Finish(ZipWriter *writer);

#endif
