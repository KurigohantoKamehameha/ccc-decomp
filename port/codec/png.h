// Reads and writes PNG pictures.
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
// Makes a PNG file, with a table when there are at most 256 colours. The caller frees it. Returns 0 without memory.
uint8_t *Png_Encode(const uint32_t *pixels, int width, int height, int *size);

#ifdef __cplusplus
}
#endif

#endif
