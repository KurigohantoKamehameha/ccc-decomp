// Compresses for ZIP and PNG files: quick and simple, with the fixed codes of the format.
#ifndef PORT_DEFLATE_H
#define PORT_DEFLATE_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// The most bytes that can come out for so many bytes
int Deflate_GetRoom(int size);
// Returns how many bytes came out, or -1 without memory.
int Deflate(const uint8_t *data, int size, uint8_t *out);
// The checksum of ZIP and PNG files. The first call gets 0.
uint32_t Deflate_Checksum(uint32_t sum, const uint8_t *data, int size);

#ifdef __cplusplus
}
#endif

#endif
