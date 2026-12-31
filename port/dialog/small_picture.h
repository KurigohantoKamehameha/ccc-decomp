// The small picture of the place that a save shows. It is taken before a menu covers what the game was showing.
#ifndef PORT_SMALL_PICTURE_H
#define PORT_SMALL_PICTURE_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define SMALL_WIDTH 256
#define SMALL_HEIGHT 144
#define SMALL_POINTS (SMALL_WIDTH * SMALL_HEIGHT)

// Asks for one. The platform passes on what it shows next or already shows, with red in the lowest byte.
void SmallPicture_Request(void);
int SmallPicture_IsWanted(void);
void SmallPicture_Take(const uint32_t *pixels, int width, int height);
// The last one, with 16 bits for a point and red in the lowest ones, or 0.
const uint16_t *SmallPicture_Get(void);

#ifdef __cplusplus
}
#endif

#endif
