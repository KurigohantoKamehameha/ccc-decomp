#include "game/funcs.h"
#include "game/save_dialog.h"

extern "C" void SaveDialog_FreeIcons(SaveDialog *saveDialog)
{
    if (!(saveDialog->dataBuffer == 0)) {
        File_Free(saveDialog->dataBuffer);
        saveDialog->dataBuffer = 0;
    }
    if (!(saveDialog->icon0Buffer == 0)) {
        File_Free(saveDialog->icon0Buffer);
        saveDialog->icon0Buffer = 0;
    }
    if (!(saveDialog->icon1Buffer == 0)) {
        File_Free(saveDialog->icon1Buffer);
        saveDialog->icon1Buffer = 0;
    }
    if (!(saveDialog->pictureBuffer == 0)) {
        File_Free(saveDialog->pictureBuffer);
        saveDialog->pictureBuffer = 0;
    }
    if (!(saveDialog->soundBuffer == 0)) {
        File_Free(saveDialog->soundBuffer);
        saveDialog->soundBuffer = 0;
    }
    return;
}
