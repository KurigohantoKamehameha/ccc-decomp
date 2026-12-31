#ifndef GAME_FILE_BUF_FUNCS_H
#define GAME_FILE_BUF_FUNCS_H

#include "game/addr.h"

typedef struct FileBuffer FileBuffer;
typedef struct FileRef FileRef;

#ifdef __cplusplus
extern "C" {
#endif
FileRef *FileBuf_Ctor(FileRef *ref);
void FileBuf_Dtor(Addr fileBuf, int flag);
void FileBuf_Load(FileRef *ref, Addr name);
void FileBuf_Release(FileBuffer *buf);
#ifdef __cplusplus
}
#endif

#endif
