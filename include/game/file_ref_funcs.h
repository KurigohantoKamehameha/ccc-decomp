#ifndef GAME_FILE_REF_FUNCS_H
#define GAME_FILE_REF_FUNCS_H

#include "game/addr.h"

typedef struct FileRef FileRef;
typedef struct PopupDialog PopupDialog;

#ifdef __cplusplus
extern "C" {
#endif
int FileRef_Free(FileRef *ref);
int FileRef_Load(Addr name, FileRef *fileRef, Addr outSize);
void FileRef_Set(PopupDialog *popupDialog, Addr data, int size);
#ifdef __cplusplus
}
#endif

#endif
