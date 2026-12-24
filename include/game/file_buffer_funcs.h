#ifndef GAME_FILE_BUFFER_FUNCS_H
#define GAME_FILE_BUFFER_FUNCS_H

typedef struct FileBuffer FileBuffer;

#ifdef __cplusplus
extern "C" {
#endif
FileBuffer *FileBuffer_Ctor(FileBuffer *fileBuffer);
void FileBuffer_Dtor(FileBuffer *fileBuffer, int flag);
#ifdef __cplusplus
}
#endif

#endif
