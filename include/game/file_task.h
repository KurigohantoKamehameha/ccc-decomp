#ifndef GAME_FILE_TASK_H
#define GAME_FILE_TASK_H

#include "game/dlist.h"


typedef struct FileTask {
    char name[0x40];
    unsigned int flags;
    unsigned int state;
    long long size;
    void *data;
    int heap;
    void *(*create)(int, int);
    void (*release)(void *);
    DListNode link;
} FileTask;

#endif
