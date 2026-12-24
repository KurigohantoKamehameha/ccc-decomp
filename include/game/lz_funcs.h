#ifndef GAME_LZ_FUNCS_H
#define GAME_LZ_FUNCS_H

extern "C" {
unsigned char *Lz_Decode(unsigned char *src, int size, int *outSize, void *(*create)(int, int), int arg4);
}

#endif
