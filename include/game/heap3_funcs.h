#ifndef GAME_HEAP3_FUNCS_H
#define GAME_HEAP3_FUNCS_H

extern "C" {
void Heap3_Delete(void *p);
void *Heap3_NewArrayTagged(int size, int tagged);
void *Heap3_NewTagged(int size, int tagged);
}

#endif
