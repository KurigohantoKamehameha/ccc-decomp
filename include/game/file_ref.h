#ifndef GAME_FILE_REF_H
#define GAME_FILE_REF_H


typedef struct FileRef {
    void *data;
    unsigned int size;
    int flags;
} FileRef;

#endif
