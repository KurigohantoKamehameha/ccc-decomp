// Decodes the pictures of texture packs.
#ifndef PORT_PICTURE_H
#define PORT_PICTURE_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Returns 0 when the program was built without a decoder.
int Picture_Start(void);
// Reads the size of a KTX2 file from its first bytes. Returns 0 when it is no such file.
int Picture_ReadSize(const uint8_t *file, int size, int *width, int *height);
// Fills in all points, red in the first byte. Can run on several threads.
int Picture_Decode(const uint8_t *file, int size, uint32_t *pixels, int count);

#ifdef __cplusplus
}
#endif

#endif
