#ifndef GAME_ELEM_FUNCS_H
#define GAME_ELEM_FUNCS_H

typedef struct Emitter Emitter;
typedef struct Item Item;

#ifdef __cplusplus
extern "C" {
#endif
void Elem_ClearNoFail(Item *item);
Emitter *Elem_NewOrFail(void);
#ifdef __cplusplus
}
#endif

#endif
