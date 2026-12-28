#ifndef GAME_FILE_REF_FUNCS_H
#define GAME_FILE_REF_FUNCS_H

typedef struct FileRef FileRef;
typedef struct PopupDialog PopupDialog;

#ifdef __cplusplus
extern "C" {
#endif
int FileRef_Free(FileRef *ref);
int FileRef_Load(int name, FileRef *fileRef, int outSize);
void FileRef_Set(PopupDialog *popupDialog, int data, int size);
#ifdef __cplusplus
}
#endif

#endif
