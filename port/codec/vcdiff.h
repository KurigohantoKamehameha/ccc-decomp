// Applies patches in the VCDIFF format (RFC 3284), as xdelta writes them without further compression.
#ifndef PORT_VCDIFF_H
#define PORT_VCDIFF_H

#include <stdint.h>

// Returns the patched file, to be freed by the caller, or 0 when the patch is damaged or made for another file.
uint8_t *Vcdiff_Apply(const uint8_t *patch, int patchSize, const uint8_t *original, int size, int *newSize);

#endif
