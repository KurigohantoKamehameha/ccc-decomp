// Reads PNG pictures.
#ifndef PORT_PNG_H
#define PORT_PNG_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Returns 0 when the file is no PNG picture, or one with interlaced lines.
int Png_ReadSize(const uint8_t *file, int size, int *width, int *height);
// Fills in all points, red in the first byte. Can run on several threads.
int Png_Decode(const uint8_t *file, int size, uint32_t *pixels, int count);

#ifdef __cplusplus
}
#endif

#endif
