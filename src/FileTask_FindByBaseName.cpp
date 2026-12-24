#include "game/file_task.h"
#include "game/file_task_funcs.h"
#include "game/libc_funcs.h"
#include "game/path_funcs.h"
#include "game/file_task_globals.h"

extern "C" {

FileTask *FileTask_FindByBaseName(const char *name)
{
    DListNode *n;
    for (n = g_FileTaskList.next; n != &g_FileTaskList; n = n->next) {
        FileTask *o = (FileTask *)n->data;
        if (o->state != 0x32 && o->state != 0x33) {
            char buf[0x100];
            Path_StripExt((const char *)o, buf);
            if (strcmp(buf, name) == 0)
                return o;
        }
    }
    return 0;
}
}
