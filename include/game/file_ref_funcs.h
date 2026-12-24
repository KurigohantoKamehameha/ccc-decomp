#ifndef GAME_FILE_REF_FUNCS_H
#define GAME_FILE_REF_FUNCS_H

struct FileRef;
struct PopupDialog;

extern "C" {
int FileRef_Free(FileRef *ref);
int FileRef_Load(int name, FileRef *fileRef, int outSize);
void FileRef_Set(PopupDialog *popupDialog, int p1, int p2);
}

#endif
