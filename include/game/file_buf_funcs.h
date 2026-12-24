#ifndef GAME_FILE_BUF_FUNCS_H
#define GAME_FILE_BUF_FUNCS_H

struct FileBuffer;
struct FileRef;

extern "C" {
FileRef *FileBuf_Ctor(FileRef *ref);
void FileBuf_Dtor(int p0, int p1);
void FileBuf_Load(FileRef *ref, int name);
void FileBuf_Release(FileBuffer *buf);
}

#endif
