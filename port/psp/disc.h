#ifndef PORT_DISC_H
#define PORT_DISC_H

#include <stdint.h>

// Finds a file on the disc image. Returns 0 when there is none.
int Disc_Find(const char *path, int64_t *offset, int64_t *size);
int Disc_Read(int64_t offset, void *to, int size);

#endif
