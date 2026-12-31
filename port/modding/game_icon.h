// The icon of the window: the last letter of the game's title picture, from the player's own installed data.
#ifndef PORT_GAME_ICON_H
#define PORT_GAME_ICON_H

#include <stdint.h>

#define GAME_ICON_SIZE 144

// Rows from the top, red in the lowest byte. Freed by the caller; 0 when the title picture cannot be found.
uint32_t *GameIcon_Load(void);

#endif
