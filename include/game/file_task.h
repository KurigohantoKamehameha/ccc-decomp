#ifndef GAME_FILE_TASK_H
#define GAME_FILE_TASK_H

#include "game/ref.h"
#include "game/dlist.h"


enum FileTaskState {
    FILE_TASK_NEW = 0,
    FILE_TASK_READ = 10,
    FILE_TASK_READING = 20,
    FILE_TASK_LOADED = 30,
    FILE_TASK_REGISTER = 40,
    FILE_TASK_CANCEL = 50,
    FILE_TASK_CANCELLING = 51
};

typedef struct FileTask {
    char name[0x40];
    unsigned int flags;
    unsigned int state;
    long long size;
    REF(void) data;
    int heap;
    REF_FUNCTION(void *, create, (int, int));
    REF_FUNCTION(void, release, (void *));
    DListNode link;
} FileTask;

#endif
