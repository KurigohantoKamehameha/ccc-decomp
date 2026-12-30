#ifndef PORT_DISC_H
#define PORT_DISC_H

#include <stdint.h>

// Opens a disc image. Returns 0 when the file cannot be read or is no disc image.
int Disc_Open(const char *path);
void Disc_Close(void);
// Finds a file on the disc image. Returns 0 when there is none.
int Disc_Find(const char *path, int64_t *offset, int64_t *size);
int Disc_Read(int64_t offset, void *to, int size);

#endif
