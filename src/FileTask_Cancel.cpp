#include "game/file_task.h"

extern "C" void FileTask_Remove(FileTask *);

extern "C" int FileTask_Cancel(FileTask *fileTask)
{
    if (fileTask) {
        if (fileTask->state != 0x32 && fileTask->state != 0x33) {
            if (fileTask->state == 0x14)
                fileTask->state = 0x32;
            else
                FileTask_Remove(fileTask);
            return 1;
        }
    }
    return 0;
}
