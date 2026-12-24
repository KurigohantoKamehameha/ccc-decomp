#ifndef GAME_FILE_BUFFER_FUNCS_H
#define GAME_FILE_BUFFER_FUNCS_H

struct FileBuffer;

extern "C" {
FileBuffer *FileBuffer_Ctor(FileBuffer *fileBuffer);
void FileBuffer_Dtor(FileBuffer *fileBuffer, int flag);
}

#endif
