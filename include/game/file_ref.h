#ifndef GAME_FILE_REF_H
#define GAME_FILE_REF_H

#include "game/ref.h"


enum FileRefFlag {
    FILE_REF_OWNS_DATA = 0x1
};

typedef struct FileRef {
    REF(void) data;
    unsigned int size;
    int flags;
} FileRef;

#endif
