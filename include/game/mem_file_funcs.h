#ifndef GAME_MEM_FILE_FUNCS_H
#define GAME_MEM_FILE_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
unsigned int MemFile_Read(int data, unsigned int fileSize, unsigned char *dst, int offset, unsigned int size);
#ifdef __cplusplus
}
#endif

#endif
