#ifndef GAME_SAVE_DIALOG_H
#define GAME_SAVE_DIALOG_H

#include "game/vec.h"

// LOAD_EXTRA reads the first game's save for its clear bonus.
enum SaveDialogMode {
    SAVE_DIALOG_NONE = -1,
    SAVE_DIALOG_SAVE = 0,
    SAVE_DIALOG_LOAD = 1,
    SAVE_DIALOG_DELETE = 2,
    SAVE_DIALOG_LOAD_EXTRA = 3
};

typedef struct SaveDialog {
    void *info;
    int mode;
    unsigned char active;
    unsigned char done;
    char padA[0x2];
    char params[1];
    char padD[0x1B];
    int result;
    char pad2C[0x5AC];
    int cancelResult;
    char pad5DC[0x30];
    void *icon0Buffer;
    int icon0Size;
    void *icon1Buffer;
    int icon1Size;
    void *pictureBuffer;
    int pictureSize;
    void *soundBuffer;
    int soundSize;
    void *dataBuffer;
    int dataBufferSize;
    int dataFileSize;
    int pad638;
    int f63C;
    int dataSize;
} SaveDialog;

#endif
