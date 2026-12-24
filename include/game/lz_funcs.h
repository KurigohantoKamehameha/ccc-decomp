#ifndef GAME_LZ_FUNCS_H
#define GAME_LZ_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
unsigned char *Lz_Decode(unsigned char *src, int size, int *outSize, void *(*create)(int, int), int arg4);
#ifdef __cplusplus
}
#endif

#endif
