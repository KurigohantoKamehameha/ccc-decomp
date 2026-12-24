#include "game/file_task.h"

extern "C" void FileTask_Remove(FileTask *);

extern "C" int FileTask_Cancel(FileTask *f)
{
    if (f) {
        if (f->state != 0x32 && f->state != 0x33) {
            if (f->state == 0x14)
                f->state = 0x32;
            else
                FileTask_Remove(f);
            return 1;
        }
    }
    return 0;
}
