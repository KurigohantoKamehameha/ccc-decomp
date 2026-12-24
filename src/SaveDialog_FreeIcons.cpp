#include "game/funcs.h"
#include "game/save_dialog.h"

extern "C" void SaveDialog_FreeIcons(SaveDialog *p0)
{
    if (!(p0->dataBuffer == 0)) {
        File_Free(p0->dataBuffer);
        p0->dataBuffer = 0;
    }
    if (!(p0->icon0Buffer == 0)) {
        File_Free(p0->icon0Buffer);
        p0->icon0Buffer = 0;
    }
    if (!(p0->icon1Buffer == 0)) {
        File_Free(p0->icon1Buffer);
        p0->icon1Buffer = 0;
    }
    if (!(p0->pictureBuffer == 0)) {
        File_Free(p0->pictureBuffer);
        p0->pictureBuffer = 0;
    }
    if (!(p0->soundBuffer == 0)) {
        File_Free(p0->soundBuffer);
        p0->soundBuffer = 0;
    }
    return;
}
