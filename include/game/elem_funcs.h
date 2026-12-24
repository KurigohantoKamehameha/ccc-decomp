#ifndef GAME_ELEM_FUNCS_H
#define GAME_ELEM_FUNCS_H

struct Emitter;
struct Item;

extern "C" {
void Elem_ClearNoFail(Item *item);
Emitter *Elem_NewOrFail(void);
}

#endif
