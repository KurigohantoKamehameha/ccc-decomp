// Copies the game's data from the player's disc image into the data folder. After that the image is not needed any more. The image with
// the English patch adds the second language to an installed Japanese version, and also works alone.
#ifndef PORT_INSTALL_H
#define PORT_INSTALL_H

typedef enum InstallState {
    INSTALL_COMPLETE,
    // Only the decrypted executable is missing. Discs have it encrypted, so the player may have to choose it as a file of its own.
    INSTALL_NEEDS_EXECUTABLE,
    INSTALL_NEEDS_IMAGE
} InstallState;

InstallState Install_GetState(void);
// Takes a disc image, the decrypted executable or a texture pack. Returns 0 when it worked, otherwise what to tell the player. An installation that is
// already there stays usable then.
const char *Install_Run(const char *path);

#endif
