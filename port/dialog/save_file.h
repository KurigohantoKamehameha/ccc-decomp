// The saves of the port: one file for each place of the game's list, without encryption.
#ifndef PORT_SAVE_FILE_H
#define PORT_SAVE_FILE_H

#include "../platform/platform.h"

#ifdef __cplusplus
extern "C" {
#endif

// The places of the port itself, next to those of the game
#define SAVE_GAME "NPJH50505"
#define SAVE_SLOT_AUTO "AUTO"
#define SAVE_SLOT_QUICK "QUICK"
// Only there while the program starts again in the other language
#define SAVE_SLOT_LANGUAGE "LANGUAGE"

#define SAVE_TITLE_SIZE 0x80
#define SAVE_DETAIL_SIZE 0x400

typedef struct SaveInfo {
    char title[SAVE_TITLE_SIZE];
    char detail[SAVE_DETAIL_SIZE];
    PlatformDate date;
} SaveInfo;

// They return 0 when the save is not there, is damaged or could not be written. A failed Write leaves the old save as it was.
// The last three saves of each place are kept in the folder backup, and the newest good one stands in for a damaged save.
int SaveFile_ReadInfo(const char *game, const char *slot, SaveInfo *info);
int SaveFile_Read(const char *game, const char *slot, void *data, int size);
// The picture (see small_picture.h) may be 0.
int SaveFile_Write(
    const char *game, const char *slot, const SaveInfo *info, const void *data, int size, const uint16_t *picture);
int SaveFile_ReadPicture(const char *game, const char *slot, uint16_t *picture);
// A save folder copied from a PSP. The first game's is enough for the bonus this one gives for it.
int SaveFile_IsPspFolder(const char *game, const char *slot);
int SaveFile_Remove(const char *game, const char *slot);

#ifdef __cplusplus
}
#endif

#endif
