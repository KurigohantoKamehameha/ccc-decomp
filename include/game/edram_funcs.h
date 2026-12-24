#ifndef GAME_EDRAM_FUNCS_H
#define GAME_EDRAM_FUNCS_H

extern "C" {
void Edram_Delete(void *p);
int Edram_GetFreeSize(void);
void Edram_Init(void);
void Edram_InitHeap(void);
void *Edram_New(unsigned int size, const char *file, int line);
}

#endif
