// Copies the game's data from the player's disc image into the data folder. After that the image is not needed any more.
#ifndef PORT_INSTALL_H
#define PORT_INSTALL_H

int Install_IsComplete(void);
// Returns 0 when it worked, otherwise what to tell the player. An installation that is already there stays usable then.
const char *Install_Run(const char *image);

#endif
