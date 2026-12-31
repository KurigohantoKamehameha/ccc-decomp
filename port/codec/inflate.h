// Unpacks what ZIP and PNG files hold.
#ifndef PORT_INFLATE_H
#define PORT_INFLATE_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Returns how many bytes came out, or -1 when the data is damaged or has no room.
int Inflate(const uint8_t *data, int size, uint8_t *out, int room);

#ifdef __cplusplus
}
#endif

#endif
