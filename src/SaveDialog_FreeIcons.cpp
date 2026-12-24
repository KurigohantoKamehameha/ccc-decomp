#include "game/save_dialog.h"
#include "game/file_funcs.h"
#include "game/save_dialog_funcs.h"

void SaveDialog_FreeIcons(SaveDialog *saveDialog)
{
    if (!(saveDialog->dataBuffer == 0)) {
        File_Free((void *)saveDialog->dataBuffer);
        saveDialog->dataBuffer = 0;
    }
    if (!(saveDialog->icon0Buffer == 0)) {
        File_Free((void *)saveDialog->icon0Buffer);
        saveDialog->icon0Buffer = 0;
    }
    if (!(saveDialog->icon1Buffer == 0)) {
        File_Free((void *)saveDialog->icon1Buffer);
        saveDialog->icon1Buffer = 0;
    }
    if (!(saveDialog->pictureBuffer == 0)) {
        File_Free((void *)saveDialog->pictureBuffer);
        saveDialog->pictureBuffer = 0;
    }
    if (!(saveDialog->soundBuffer == 0)) {
        File_Free((void *)saveDialog->soundBuffer);
        saveDialog->soundBuffer = 0;
    }
    return;
}
