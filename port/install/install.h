// Copies the game's data from the player's disc image into the data folder. After that the image is not needed any more. An image with
// a translation adds its language to an installed Japanese version, and also works alone.
#ifndef PORT_INSTALL_H
#define PORT_INSTALL_H

typedef enum InstallState {
    INSTALL_COMPLETE,
    // Only the decrypted executable is missing. Discs have it encrypted, so the player may have to choose it as a file of its own.
    INSTALL_NEEDS_EXECUTABLE,
    INSTALL_NEEDS_IMAGE
} InstallState;

InstallState Install_GetState(void);

typedef enum InstallFile {
    INSTALL_FILE_UNKNOWN,
    INSTALL_FILE_JAPANESE,
    // Complete as well, but the English patch does not fit it: the PlayStation Store version, or one that was decrypted
    INSTALL_FILE_JAPANESE_ALONE,
    // Its executable cannot be read and has to come as a file of its own.
    INSTALL_FILE_JAPANESE_LOCKED,
    INSTALL_FILE_ENGLISH,
    INSTALL_FILE_CHINESE,
    INSTALL_FILE_EXECUTABLE,
    INSTALL_FILE_TEXTURES,
    INSTALL_FILE_PATCH
} InstallFile;
// Looks at a file without installing it. Returns 0 when it can be used, otherwise what to tell the player.
const char *Install_Check(const char *path, InstallFile *kind);
// Whether the Japanese disc image is installed in a way the English patch can be applied to
int Install_CanPatch(void);
// Makes the English version from the installed Japanese one and the ZIP file of the English patch. The options are those of english_patch.h.
const char *Install_AddPatch(const char *path, int options);
// Takes a disc image, the decrypted executable or a texture pack. Returns 0 when it worked, otherwise what to tell the player. An installation that is
// already there stays usable then. The ZIP file of the English patch is used without options.
const char *Install_Run(const char *path);

#endif
